#include "sys.h"
#include "usart.h"	  

#if USART2_CONFIG_ENABLED > 0
u8 Usart2Buffer[USART2_BUFFER_LEN] = {0};
u16 Usart2Wptr = 0;
u16 Usart2Rptr = 0;
#endif

//printf函数重定向到串口1
#if 1
#pragma import(__use_no_semihosting)
//标准库需要的支持函数
struct __FILE
{
    int handle;

};

FILE __stdout;
//定义_sys_exit()以避免使用半主机模式
void _sys_exit(int x)
{
    x = x;
}
//重定义fputc函数
int fputc(int ch, FILE *f)
{
    while((USART2->SR & 0X40) == 0); //循环发送,直到发送完毕

    USART2->DR = (u8) ch;
    return ch;
	
}
#endif

  
void uart_init(u32 bound){
  //GPIO端口设置
  GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	 
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
  
	//USART1_TX   GPIOA.9
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2; //PA.9
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//复用推挽输出
  GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.9
   
  //USART1_RX	  GPIOA.10初始化
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;//PA10
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
  GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.10  

  //Usart1 NVIC 配置
  NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=1 ;//抢占优先级3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;		//子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器
  
   //USART 初始化设置

	USART_InitStructure.USART_BaudRate = bound;//串口波特率
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
	USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式

  USART_Init(USART2, &USART_InitStructure); //初始化串口1
  USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);//开启串口接受中断
  USART_Cmd(USART2, ENABLE);                    //使能串口1 

}

#if USART2_CONFIG_ENABLED > 0
void USART2_BufferWrite(u8 ntemp)
{
    if((Usart2Wptr + 1) % USART2_BUFFER_LEN == Usart2Rptr) // full
    {
        return;
    }

    Usart2Buffer[Usart2Wptr] = ntemp;  
    
    Usart2Wptr = (Usart2Wptr + 1) % USART2_BUFFER_LEN;
}

u8 USART2_BufferRead(u8 *data)
{
    if(Usart2Rptr == Usart2Wptr) // empty
    {
        return 0;
    }

    *data = Usart2Buffer[Usart2Rptr];
			
    Usart2Rptr = (Usart2Rptr + 1) % USART2_BUFFER_LEN;
    return 1;
}
void USART2_IRQHandler(void)
{
    if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
    {
        uint8_t nTemp = USART_ReceiveData(USART2);
        USART_ClearITPendingBit(USART2, USART_IT_RXNE); //clear flag
        USART2_BufferWrite(nTemp);
		/************************************************/ 					
    }

    if(USART_GetFlagStatus(USART2, USART_FLAG_ORE) == SET)  //overflow
    {
        USART_ReceiveData(USART2); // delete data
        USART_ClearFlag(USART2, USART_FLAG_ORE);
    }
}
#endif

/* ============ 远程升级相关 ============ */
#define FLASH_NEED_UPGRADE    0x0803E000   // 是否需要升级 0x01=是
#define FLASH_UPGRADE_BLOCK   0x0803E800   // 升级到哪个区 0x0B=B


void flash_write_flag(u32 addr, u16 value)
{
    FLASH_Unlock();
    FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);
    FLASH_ErasePage(addr);
    FLASH_ProgramHalfWord(addr, value);
    FLASH_Lock();
}

void usb_send_prepare_ok(void)
{
    u8 dat[8] = {0xAA, 0x55, 0x11, 0x00, 0x00, 0x00, 0x0D, 0x0A};
    u8 i;
    for(i = 0; i < 8; i++)
        USB_USART_SendData(dat[i]);
}
void usb_send_prepare_already(void)
{
    u8 dat[8] = {0xAA, 0x55, 0x11, 0x01, 0x00, 0x00, 0x0D, 0x0A};
    u8 i;
    for(i = 0; i < 8; i++)
        USB_USART_SendData(dat[i]);
}

void handle_prepare_upgrade(void)
{
    // 编译 B 区版本时, Keil Define 里加 APP_SLOT_B 
#ifdef APP_SLOT_B
    uint16_t target_block = 0x0A;   // B区运行 -> 升级写到 A 
#else
    uint16_t target_block = 0x0B;   // A区运行 -> 升级写到 B 
#endif

    flash_write_flag(FLASH_UPGRADE_BLOCK, target_block);
    flash_write_flag(FLASH_NEED_UPGRADE, 0x01);
    usb_send_prepare_ok();
    Delay_ms(100);
    NVIC_SystemReset();
}

u8 USB_data = 0;
u16 USB_count = 0;
u8 USB_ntmp[500] = {0};
char USB_restr[500] = {0};

void USB_CMD(void)
{
        if(UsbUsart_BufferRead(&USB_data))
        {
            USB_count++;
            USB_count = USB_count % 500;
            USB_ntmp[USB_count] = USB_data;

            if(USB_count >= 2 && USB_ntmp[USB_count - 1] == 0x0D && USB_ntmp[USB_count] == 0x0A)
            {
                memset(USB_restr, 0, sizeof(USB_restr));
                memcpy(USB_restr, &USB_ntmp[1], USB_count - 1);
                	  

                if(USB_count >= 8 && USB_ntmp[USB_count - 7] == 0xAA && USB_ntmp[USB_count - 6] == 0x55)
                {							
										if(USB_ntmp[USB_count - 5] == 0x01 && USB_ntmp[USB_count - 4] == 0x01)
										{	
                         printf("开启远程传输模式\r\n");
											
												 MCP4725_WriteData(MCP4725_ADDR_DAC1, 232);
												 MCP4725_WriteData(MCP4725_ADDR_DAC2, 227);
													
												 DAC1_SetVoltage(0.225, 3.3);
											
											   device_mode=0;
											   enable_mode=1;
										}	
										if(USB_ntmp[USB_count - 5] == 0x02 && USB_ntmp[USB_count - 4] == 0x01)
										{	
											   device_mode=1;
											   tech_num=USB_ntmp[USB_count - 3];
                         printf("开启教学模式：%d\r\n",tech_num);
											
										}	
										if(USB_ntmp[USB_count - 5] == 0x05 && USB_ntmp[USB_count - 4] == 0x01)
										{	
												 MCP4725_WriteData(MCP4725_ADDR_DAC1, 0);
												 MCP4725_WriteData(MCP4725_ADDR_DAC2, 0);
													
												 DAC1_SetVoltage(0, 3.3);
											
											   enable_mode=0;
											   device_mode=0;
											   tech_num=1;
                         printf("停止\r\n");
											
										}
										if(USB_ntmp[USB_count - 5] ==0x17)
										{
											usb_send_version();
										}
										if(USB_ntmp[USB_count - 5] == 0x10)
										{
													//版本号在frame的第4字节，第5字节，第6字节
											u32 new_version = (USB_ntmp[USB_count - 4] << 16) | (USB_ntmp[USB_count - 3] << 8) | USB_ntmp[USB_count - 2];

											if(new_version == APP_VERSION)
											{
													printf("已是最新版本, 不升级\r\n");
													usb_send_prepare_already();   /* AA 55 11 01 00 00 0D 0A */
											}
											else
											{
													printf("准备升级\r\n");
													handle_prepare_upgrade();
											}
										}	
								}
	
                if(USB_count >= 11 && USB_ntmp[USB_count - 10] == 0xAA && USB_ntmp[USB_count - 9] == 0x55)
                {							
										if(USB_ntmp[USB_count - 8] == 0x09)
										{	
												 recv_cun_H=USB_ntmp[USB_count - 7];
												 recv_cun_L=USB_ntmp[USB_count - 6];
												 recv_guan_H=USB_ntmp[USB_count - 5];
												 recv_guan_L=USB_ntmp[USB_count - 4];
												 recv_chi_H=USB_ntmp[USB_count - 3];
												 recv_chi_L=USB_ntmp[USB_count - 2];
										}	
											
								} 								
//**************************************************************//		
             USB_count = 0;								
            }
	   }
				
}


//USART发送单字节
void USART_SendByte(USART_TypeDef* USARTx, uint8_t byte)
{
    /* 发送一个字节数据到USART */
    USART_SendData(USARTx, byte);

    /* 等待发送数据寄存器为空 */
    while(USART_GetFlagStatus(USARTx, USART_FLAG_TXE) == RESET);
}

//USART发送长度字符串
void USART_SendBytes(USART_TypeDef* USARTx, uint8_t *str, uint16_t len)
{
    uint16_t i;

    for(i = 0; i < len; i++)
    {
        USART_SendByte(USARTx, str[i]);
    }
}

//打印调试信息
void USART_DEBUG(char *str)
{
        while(*str != '\0')
        {
            USART_SendByte(USART2, *str++);
        }
    
}
