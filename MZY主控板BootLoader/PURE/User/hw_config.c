#include "hw_config.h"
#include "usb_lib.h"
#include "usb_pwr.h"
#include "usb_istr.h"

/* USB 发送 FIFO */
_usb_usart_fifo uu_txfifo;

/* ================= USB 中断 ================= */

void USB_LP_CAN1_RX0_IRQHandler(void)
{
    USB_Istr();
}

void USBWakeUp_IRQHandler(void)
{
    EXTI_ClearITPendingBit(EXTI_Line18);
}

/* ================= USB 时钟 ================= */

/* USB clk = 48MHz @ HCLK = 72MHz */
void Set_USBClock(void)
{
    RCC_USBCLKConfig(RCC_USBCLKSource_PLLCLK_1Div5);   /* USBclk = PLLclk/1.5 = 48MHz */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USB, ENABLE);
}

/* ================= 低功耗(usb_pwr.c 会调用) ================= */

void Enter_LowPowerMode(void)
{
    bDeviceState = SUSPENDED;
}

void Leave_LowPowerMode(void)
{
    bDeviceState = CONFIGURED;
}

/* ================= USB 中断配置 ================= */

void USB_Interrupts_Config(void)
{
    NVIC_InitTypeDef NVIC_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;

    EXTI_ClearITPendingBit(EXTI_Line18);
    EXTI_InitStructure.EXTI_Line    = EXTI_Line18;      /* USB 从挂起唤醒 */
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    /* USB 中断 */
    NVIC_InitStructure.NVIC_IRQChannel                   = USB_LP_CAN1_RX0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    /* USB 唤醒中断 */
    NVIC_InitStructure.NVIC_IRQChannel                   = USBWakeUp_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

/* ================= USB 库回调 ================= */

/* 1.5K 上拉电阻恒上拉, 此函数不操作 GPIO */
void USB_Cable_Config(FunctionalState NewState)
{
    (void)NewState;
}

/* 不填唯一序列号, USB 也能正常枚举(用 usb_desc.c 里的默认序列号) */
void Get_SerialNum(void)
{
}

/* USB 虚拟串口配置回调: 复位发送 FIFO */
uint8_t USART_Config(void)
{
    uu_txfifo.readptr  = 0;
    uu_txfifo.writeptr = 0;
    return 1;
}

/* ================= USB 连接/断开 ================= */

/* USB 使能连接/断开
 * enable: 1=连接(退出断电)  0=断开(断电 + PA12 拉低)
 */
void USB_Port_Set(uint8_t enable)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    if (enable)
    {
        _SetCNTR(_GetCNTR() & (~(1 << 1)));   /* 退出断电模式 */
    }
    else
    {
        _SetCNTR(_GetCNTR() | (1 << 1));      /* 断电模式 */
        GPIOA->CRH &= 0xFFF00FFF;
        GPIOA->CRH |= 0x00033000;             /* PA11, PA12 推挽输出 */
        GPIOA->BRR  = (1 << 12);              /* PA12 = 0 */
    }
}

/* ================= USB 接收环形缓冲 ================= */

static uint8_t  UsbRxBuffer[USB_RX_BUF_SIZE];
static uint16_t UsbWptr = 0;
static uint16_t UsbRptr = 0;

/* 接收回调里调用: 写入一字节到环形缓冲 */
void UsbUsart_BufferWrite(uint8_t data)
{
    uint16_t next = (UsbWptr + 1) % USB_RX_BUF_SIZE;
    if (next == UsbRptr)
        return;                          /* 缓冲满, 丢弃 */

    UsbRxBuffer[UsbWptr] = data;
    UsbWptr = next;
}

/* 主循环里调用: 从环形缓冲读一字节
 * 返回 1=读到, 0=空
 */
uint8_t UsbUsart_BufferRead(uint8_t* data)
{
    if (UsbRptr == UsbWptr)
        return 0;

    *data = UsbRxBuffer[UsbRptr];
    UsbRptr = (UsbRptr + 1) % USB_RX_BUF_SIZE;
    return 1;
}

/* ================= USB 发送 ================= */

/* 发送一字节到 USB 发送 FIFO(SOF 时由 EP1_IN_Callback 发出去) */
void USB_USART_SendData(uint8_t data)
{
    uu_txfifo.buffer[uu_txfifo.writeptr] = data;
    uu_txfifo.writeptr++;
    if (uu_txfifo.writeptr == USB_USART_TXFIFO_SIZE)
    {
        uu_txfifo.writeptr = 0;
    }
}
