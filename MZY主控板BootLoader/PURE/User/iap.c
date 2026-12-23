#include "iap.h"
#include "flash.h"
#include "hw_config.h"
#include "usb_lib.h"
#include "usb_pwr.h"

/* YQ2 J2 pin 3: USART2 TX on PA2, 115200 8N1. */
static void debug_uart_init(void)
{
    GPIO_InitTypeDef gpio;
    USART_InitTypeDef uart;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
    gpio.GPIO_Pin = GPIO_Pin_2;
    gpio.GPIO_Mode = GPIO_Mode_AF_PP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio);

    USART_StructInit(&uart);
    uart.USART_BaudRate = 115200;
    uart.USART_Mode = USART_Mode_Tx;
    USART_Init(USART2, &uart);
    USART_Cmd(USART2, ENABLE);
}

static void debug_uart_write(const char *message)
{
    while (*message)
    {
        while (USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET) {}
        USART_SendData(USART2, (uint8_t)*message++);
    }
}

/* ================= 简单延时(SysTick 轮询) ================= */

static void delay_ms(uint32_t ms)
{
    uint32_t i;
    for (i = 0; i < ms; i++)
    {
        SysTick->LOAD = 72000 - 1;   /* 72MHz 下 1ms */
        SysTick->VAL  = 0;
        SysTick->CTRL = SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_CLKSOURCE_Msk;
        while (!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk));
        SysTick->CTRL = 0;
    }
}

/* ================= CRC32(标准 IEEE 802.3, 反射) ================= */

static uint32_t crc32_update(uint32_t crc, uint8_t data)
{
    uint32_t i;
    crc ^= data;
    for (i = 0; i < 8; i++)
    {
        if (crc & 1)
            crc = (crc >> 1) ^ 0xEDB88320;
        else
            crc >>= 1;
    }
    return crc;
}

/* ================= 跳转到 APP ================= */

void jump_to_app(uint32_t app_addr)
{
    uint32_t jump_addr;
    void (*app_entry)(void);

    if (((*(volatile uint32_t*)app_addr) & 0x2FFE0000) == 0x20000000)
    {
        jump_addr = *(volatile uint32_t*)(app_addr + 4);
        app_entry = (void (*)(void))jump_addr;

        __set_MSP(*(volatile uint32_t*)app_addr);
        app_entry();
    }
}

/* ================= 发送一帧 AA55 ================= */

static void send_frame(uint8_t cmd, uint8_t d1, uint8_t d2, uint8_t d3)
{
    uint8_t dat[8];
    uint8_t i;

    dat[0] = 0xAA;
    dat[1] = 0x55;
    dat[2] = cmd;
    dat[3] = d1;
    dat[4] = d2;
    dat[5] = d3;
    dat[6] = 0x0D;
    dat[7] = 0x0A;

    for (i = 0; i < 8; i++)
    {
        USB_USART_SendData(dat[i]);
    }
}

/* ================= 升级状态机 ================= */

static uint8_t page_buf[FLASH_PAGE_SIZE];   /* 全局, 避免栈溢出 */

void bootloader_upgrade(void)
{
    /* 所有变量声明放最前面(C90 要求) */
    uint16_t function_block;
    //uint16_t upgrade_block;
    uint16_t target_block;
    uint32_t flash_addr;
    uint32_t old_addr;
    uint8_t  frame[12];
    uint8_t  fi;
    uint8_t  frame_len;
    uint8_t  data_mode;
    uint32_t total_size;
    uint32_t received;
    uint32_t write_addr;
    uint32_t crc;
    uint32_t expected_crc;
    uint16_t page_cnt;
    uint8_t  b;
    uint8_t  cmd;
	  //超时回退
	  uint32_t  wait_ms;
	  uint32_t  sp;
		uint32_t  reset;
	  flash_write_flag(FLASH_NEED_UPGRADE, 0x00);

    /* 1. USB 初始化(先断开,延时,再连接,等待枚举) */
    USB_Port_Set(0);
    delay_ms(700);
    USB_Port_Set(1);
    Set_USBClock();
    USB_Interrupts_Config();
    USB_Init();
    debug_uart_init();
    debug_uart_write("BOOT WAIT 0x12\r\n");

    /* 2. 确定目标区(写不活跃的那个区) */
    function_block = flash_read_halfword(FLASH_FUNCTION_BLOCK);
    /*upgrade_block  = flash_read_halfword(FLASH_UPGRADE_BLOCK);
    if (upgrade_block == BLOCK_A || upgrade_block == BLOCK_B)
    {
        target_block = upgrade_block;
    }
    else
    {
        target_block = (function_block == BLOCK_B) ? BLOCK_A : BLOCK_B;
    }*/
		target_block = (function_block == BLOCK_B) ? BLOCK_A : BLOCK_B;
    flash_addr = (target_block == BLOCK_B) ? APP_B_ADDR : APP_A_ADDR;
    old_addr   = (function_block == BLOCK_B) ? APP_B_ADDR : APP_A_ADDR;

    /* 3. 状态机变量初始化 */
    fi           = 0;
    frame_len    = 8;
    data_mode    = 0;
    total_size   = 0;
    received     = 0;
    write_addr   = flash_addr;
    crc          = 0;
    expected_crc = 0;
    page_cnt     = 0;
		wait_ms			 = 0;

    while (1)
    {
        if (!UsbUsart_BufferRead(&b))
				{/* 没数据: 在还没开始升级前累计超时, 超时则回退旧固件 */
            if (!data_mode)
            {
                delay_ms(1);
                wait_ms++;
                if (wait_ms > 10000)      /* 10 秒没等到"开始升级" */
                {
                    flash_write_flag(FLASH_NEED_UPGRADE, 0x00);   /* 清升级标志 */
                    delay_ms(100);
                    PowerOff();
                    jump_to_app(old_addr);   /* 回退旧固件 */
                }
            }
						
            continue;
					}
				wait_ms =0;
        if (data_mode)
        {
            /* ---- 收固件数据, 攒满一页(2KB)就写 flash ---- */
            page_buf[page_cnt++] = b;
            received++;
            crc = crc32_update(crc, b);   /* 边收边算 CRC */

            if (page_cnt >= FLASH_PAGE_SIZE)
            {
                flash_write_page(write_addr, page_buf, FLASH_PAGE_SIZE);
                write_addr += FLASH_PAGE_SIZE;
                page_cnt = 0;
                send_frame(0x16, 0x00, 0x00, 0x00);   /* 页写完成 ACK */
            }

            if (received >= total_size)
            {
                /* 写完最后一页(不足 2KB) */
                if (page_cnt > 0)
                {
                    while (page_cnt & 1)      /* 补成偶数个字节 */
                        page_buf[page_cnt++] = 0xFF;
                    flash_write_page(write_addr, page_buf, page_cnt);
                    send_frame(0x16, 0x00, 0x00, 0x00);   /* 最后一块 ACK */
                }
                data_mode = 0;   /* 回到命令模式 */
            }
        }
        else
        {
            /* ---- 解析 AA55 帧 ---- */
            if (fi == 0)
            {
                if (b == 0xAA) frame[fi++] = b;
            }
            else if (fi == 1)
            {
                if (b == 0x55) frame[fi++] = b;
                else fi = 0;
            }
            else
            {
                frame[fi++] = b;
                if (fi == 3)
                {
                    /* 开始升级(0x12)帧是12字节, 其他8字节 */
                    frame_len = (frame[2] == CMD_START_UPGRADE) ? 12 : 8;
                }
                if (fi >= frame_len)
                {
                    fi = 0;
                    if (frame[frame_len - 2] == 0x0D && frame[frame_len - 1] == 0x0A)
                    {
                        cmd = frame[2];

                        if (cmd == CMD_START_UPGRADE)
                        {
                            debug_uart_write("RX 0x12\r\n");
                            /* 大小(3字节) + CRC32(4字节) */
                            total_size   = ((uint32_t)frame[3] << 16) | ((uint32_t)frame[4] << 8) | frame[5];
                            expected_crc = ((uint32_t)frame[6] << 24) | ((uint32_t)frame[7] << 16) |
                                           ((uint32_t)frame[8] << 8)  | frame[9];
                            if (total_size == 0 || total_size > APP_SIZE)
                            {
                                send_frame(CMD_ACK_START, UPGRADE_ERR_FLASH, 0, 0);
                                debug_uart_write("TXQ 0x13 0x02 SIZE ERROR\r\n");
                            }
                            else
                            {
                                received   = 0;
                                write_addr = flash_addr;
                                page_cnt   = 0;
                                crc        = 0xFFFFFFFF;
                                data_mode  = 1;
                                send_frame(CMD_ACK_START, UPGRADE_OK, 0, 0);
                                debug_uart_write("TXQ 0x13 0x00 OK\r\n");
                            }
                        }
                        else if (cmd == CMD_END_UPGRADE)
                        {
                            crc ^= 0xFFFFFFFF;   /* CRC 最终异或 */
                            if (crc == expected_crc)
                            {
                                /* CRC 对, 再校验固件归属(防止发错 A/B 固件):
                                   复位向量必须落在目标区地址范围内 */
                                sp    = *(volatile uint32_t*)flash_addr;
                                reset = *(volatile uint32_t*)(flash_addr + 4);

                                if (((sp & 0x2FFE0000) == 0x20000000) &&          /* SP 在 RAM */
                                    (reset >= flash_addr && reset < flash_addr + APP_SIZE))  /* 复位向量在目标区内 */
                                {
                                    /* 固件有效: 提交, 跳新固件 */
                                    flash_write_flag(FLASH_FUNCTION_BLOCK, target_block);
                                    flash_write_flag(FLASH_NEED_UPGRADE, 0x00);
                                    send_frame(CMD_ACK_END, UPGRADE_OK, 0, 0);
                                    delay_ms(100);
                                    PowerOff();
                                    jump_to_app(flash_addr);
                                }
                                else
                                {
                                    /* 固件归属不对(发错区): 回退旧固件, 不提交 */
                                    send_frame(CMD_ACK_END, UPGRADE_ERR_FLASH, 0, 0);
                                    flash_write_flag(FLASH_NEED_UPGRADE, 0x00);
                                    delay_ms(100);
                                    PowerOff();
                                    jump_to_app(old_addr);
                                }
                            }
                            else
                            {
                                /* CRC 不对: 回退旧固件 */
                                send_frame(CMD_ACK_END, UPGRADE_ERR_CRC, 0, 0);
                                flash_write_flag(FLASH_NEED_UPGRADE, 0x00);
                                delay_ms(100);
                                PowerOff();
                                jump_to_app(old_addr);
                            }
                        }
                    }
                }
            }
        }
    }
}
