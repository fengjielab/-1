#include "bsp_usart.h"
/**********************************************************/
typedef  void (*pFunction)(void);
pFunction Jump_To_Application;
u32 JumpAddress;
u8 write_flash_data_bit = 0;
u8 datalow = 0;
u8 datahigh = 0;
u32 flashwptr = 0;
/**********************************************************/
u8 flagEnableDebug = 1;       //debug
/**********************************************************/
#if USART1_CONFIG_ENABLED > 0
u8 Usart1Buffer[USART1_BUFFER_LEN] = {0};
u16 Usart1Wptr = 0;
u16 Usart1Rptr = 0;
#endif
/**********************************************************/
#if USART2_CONFIG_ENABLED > 0
u8 Usart2Buffer[USART2_BUFFER_LEN] = {0};
u16 Usart2Wptr = 0;
u16 Usart2Rptr = 0;
#endif
/**********************************************************/
#if USART3_CONFIG_ENABLED > 0
u8 Usart3Buffer[USART3_BUFFER_LEN] = {0};
u16 Usart3Wptr = 0;
u16 Usart3Rptr = 0;
#endif
/**********************************************************/
#if UART4_CONFIG_ENABLED > 0
u8 Uart4Buffer[USART4_BUFFER_LEN] = {0};
u16 Uart4Wptr = 0;
u16 Uart4Rptr = 0;
#endif
/**********************************************************/
#if UART5_CONFIG_ENABLED > 0
u8 Uart5Buffer[USART5_BUFFER_LEN] = {0};
u16 Uart5Wptr = 0;
u16 Uart5Rptr = 0;
#endif
//printf函数重定向到串口4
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
    while((USART1->SR & 0X40) == 0); //循环发送,直到发送完毕

    USART1->DR = (u8) ch;
    return ch;
	
}
#endif
#if USART1_CONFIG_ENABLED > 0
void USART1_BufferWrite(u8 ntemp)
{
    if((Usart1Wptr + 1) % USART1_BUFFER_LEN == Usart1Rptr) // full
    {
        return;
    }

    Usart1Buffer[Usart1Wptr] = ntemp;
		
    Usart1Wptr = (Usart1Wptr + 1) % USART1_BUFFER_LEN;
}

u8 USART1_BufferRead(u8 *data)
{
    if(Usart1Rptr == Usart1Wptr) // empty
    {
        return 0;
    }

    *data = Usart1Buffer[Usart1Rptr];
			
    Usart1Rptr = (Usart1Rptr + 1) % USART1_BUFFER_LEN;
    return 1;
}
void USART1_IRQHandler(void)
{
#if SYSTEM_SUPPORT_OS
    OSIntEnter();
#endif
    if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        uint8_t nTemp = USART_ReceiveData(USART1);
        USART_ClearITPendingBit(USART1, USART_IT_RXNE); //clear flag
        USART3_BufferWrite(nTemp);
//			  USART_SendByte(USART2,nTemp);
        /************************************************/ 					
    }

    if(USART_GetFlagStatus(USART1, USART_FLAG_ORE) == SET)  //overflow
    {
        USART_ReceiveData(USART1); // delete data
        USART_ClearFlag(USART1, USART_FLAG_ORE);
    }

#if SYSTEM_SUPPORT_OS
    OSIntExit();
#endif
}
#endif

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
#if SYSTEM_SUPPORT_OS
    OSIntEnter();
#endif

    if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
    {   
			  uint8_t nTemp = USART_ReceiveData(USART2);
        USART_ClearITPendingBit(USART2, USART_IT_RXNE); //clear flag       
       // USART2_BufferWrite(nTemp);
        USART3_BufferWrite(nTemp);
		}

    if(USART_GetFlagStatus(USART2, USART_FLAG_ORE) == SET)  //overflow
    {
        USART_ReceiveData(USART2); // delete data
        USART_ClearFlag(USART2, USART_FLAG_ORE);
    }

#if SYSTEM_SUPPORT_OS
    OSIntExit();
#endif
}
#endif

#if USART3_CONFIG_ENABLED > 0
void USART3_IRQHandler(void)
{
#if SYSTEM_SUPPORT_OS
    OSIntEnter();
#endif

    if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)
    {
        uint8_t nTemp = USART_ReceiveData(USART3);
        USART_ClearITPendingBit(USART3, USART_IT_RXNE); //clear flag
			  USART3_BufferWrite(nTemp);
    }

    if(USART_GetFlagStatus(USART3, USART_FLAG_ORE) == SET)  //overflow
    {
        USART_ReceiveData(USART3); // delete data
        USART_ClearFlag(USART3, USART_FLAG_ORE);
    }

#if SYSTEM_SUPPORT_OS
    OSIntExit();
#endif
}
void USART3_BufferWrite(u8 ntemp)
{
    if((Usart3Wptr + 1) % USART3_BUFFER_LEN == Usart3Rptr) // full
    {
			 USART_DEBUG("USART3 Full\r\n");
        return;
    }

    Usart3Buffer[Usart3Wptr] = ntemp;
		
//7B 22 6D 65 74 68 6F 64   
//22 3A 22 75 70 67 72 61 64 65   
//22 2C 22 74 79 70 65 22 3A 22   
//7A 6B 46 69 6E 69 73 68 22 7D	
		
    if(Usart3Buffer[Usart3Wptr] == 0x7D && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 1) % USART3_BUFFER_LEN] == 0x22
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 2) % USART3_BUFFER_LEN] == 0x68 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 3) % USART3_BUFFER_LEN] == 0x73
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 4) % USART3_BUFFER_LEN] == 0x69 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 5) % USART3_BUFFER_LEN] == 0x6E
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 6) % USART3_BUFFER_LEN] == 0x69 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 7) % USART3_BUFFER_LEN] == 0x46
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 8) % USART3_BUFFER_LEN] == 0x6B && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 9) % USART3_BUFFER_LEN] == 0x7A
		
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 10) % USART3_BUFFER_LEN] == 0x22 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 11) % USART3_BUFFER_LEN] == 0x3A
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 12) % USART3_BUFFER_LEN] == 0x22 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 13) % USART3_BUFFER_LEN] == 0x65
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 14) % USART3_BUFFER_LEN] == 0x70 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 15) % USART3_BUFFER_LEN] == 0x79
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 16) % USART3_BUFFER_LEN] == 0x74 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 17) % USART3_BUFFER_LEN] == 0x22
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 18) % USART3_BUFFER_LEN] == 0x2C && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 19) % USART3_BUFFER_LEN] == 0x22
		
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 20) % USART3_BUFFER_LEN] == 0x65 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 21) % USART3_BUFFER_LEN] == 0x64
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 22) % USART3_BUFFER_LEN] == 0x61 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 23) % USART3_BUFFER_LEN] == 0x72
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 24) % USART3_BUFFER_LEN] == 0x67 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 25) % USART3_BUFFER_LEN] == 0x70
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 26) % USART3_BUFFER_LEN] == 0x75 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 27) % USART3_BUFFER_LEN] == 0x22
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 28) % USART3_BUFFER_LEN] == 0x3A && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 29) % USART3_BUFFER_LEN] == 0x22
		
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 30) % USART3_BUFFER_LEN] == 0x64 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 31) % USART3_BUFFER_LEN] == 0x6F		
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 32) % USART3_BUFFER_LEN] == 0x68 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 33) % USART3_BUFFER_LEN] == 0x74
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 34) % USART3_BUFFER_LEN] == 0x65 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 35) % USART3_BUFFER_LEN] == 0x6D
            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 36) % USART3_BUFFER_LEN] == 0x22 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Wptr - 37) % USART3_BUFFER_LEN] == 0x7B)
    {
           USART_DEBUG("get finish\r\n");
		       upgrade_flag=2;
    }			
		
    Usart3Wptr = (Usart3Wptr + 1) % USART3_BUFFER_LEN;
	
//    if(Usart3Buffer[Usart3Rptr] == 0x7D && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 1) % USART3_BUFFER_LEN] == 0x22
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 2) % USART3_BUFFER_LEN] == 0x68 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 3) % USART3_BUFFER_LEN] == 0x73
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 4) % USART3_BUFFER_LEN] == 0x69 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 5) % USART3_BUFFER_LEN] == 0x6E
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 6) % USART3_BUFFER_LEN] == 0x69 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 7) % USART3_BUFFER_LEN] == 0x46
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 8) % USART3_BUFFER_LEN] == 0x6B && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 9) % USART3_BUFFER_LEN] == 0x7A
//		
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 10) % USART3_BUFFER_LEN] == 0x22 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 11) % USART3_BUFFER_LEN] == 0x3A
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 12) % USART3_BUFFER_LEN] == 0x22 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 13) % USART3_BUFFER_LEN] == 0x65
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 14) % USART3_BUFFER_LEN] == 0x70 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 15) % USART3_BUFFER_LEN] == 0x79
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 16) % USART3_BUFFER_LEN] == 0x74 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 17) % USART3_BUFFER_LEN] == 0x22
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 18) % USART3_BUFFER_LEN] == 0x2C && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 19) % USART3_BUFFER_LEN] == 0x22
//		
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 20) % USART3_BUFFER_LEN] == 0x65 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 21) % USART3_BUFFER_LEN] == 0x64
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 22) % USART3_BUFFER_LEN] == 0x61 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 23) % USART3_BUFFER_LEN] == 0x72
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 24) % USART3_BUFFER_LEN] == 0x67 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 25) % USART3_BUFFER_LEN] == 0x70
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 26) % USART3_BUFFER_LEN] == 0x75 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 27) % USART3_BUFFER_LEN] == 0x22
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 28) % USART3_BUFFER_LEN] == 0x3A && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 29) % USART3_BUFFER_LEN] == 0x22
//		
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 30) % USART3_BUFFER_LEN] == 0x64 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 31) % USART3_BUFFER_LEN] == 0x6F		
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 32) % USART3_BUFFER_LEN] == 0x68 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 33) % USART3_BUFFER_LEN] == 0x74
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 34) % USART3_BUFFER_LEN] == 0x65 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 35) % USART3_BUFFER_LEN] == 0x6D
//            && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 36) % USART3_BUFFER_LEN] == 0x22 && Usart3Buffer[(USART3_BUFFER_LEN + Usart3Rptr - 37) % USART3_BUFFER_LEN] == 0x7B)
//    {
//           USART_DEBUG("get finish\r\n");
////		       upgrade_flag=2;
//    }		
}

u8 USART3_BufferRead(u8 *data)
{
    if(Usart3Rptr == Usart3Wptr) // empty
    {
        return 0;
    }

    *data = Usart3Buffer[Usart3Rptr];
    Usart3Rptr = (Usart3Rptr + 1) % USART3_BUFFER_LEN;
    return 1;
}
#endif



#if UART4_CONFIG_ENABLED > 0
void UART4_IRQHandler(void)
{
#if SYSTEM_SUPPORT_OS
    OSIntEnter();
#endif
    if(USART_GetITStatus(UART4, USART_IT_RXNE) != RESET)
    {
        uint8_t nTemp = USART_ReceiveData(UART4);
        USART_ClearITPendingBit(UART4, USART_IT_RXNE); //clear flag
        UART4_BufferWrite(nTemp);	
    }

    if(USART_GetFlagStatus(UART4, USART_FLAG_ORE) == SET)  //overflow
    {
        USART_ReceiveData(UART4); // delete data
        USART_ClearFlag(UART4, USART_FLAG_ORE);
    }

#if SYSTEM_SUPPORT_OS
    OSIntExit();
#endif
		
}
u8 UART4_BufferRead(u8 *data)
{
    if(Uart4Rptr == Uart4Wptr) 
    {
        return 0;
    }

    *data = Uart4Buffer[Uart4Rptr];
		
    Uart4Rptr = (Uart4Rptr + 1) % USART4_BUFFER_LEN;
    return 1;
}
void UART4_BufferWrite(u8 ntemp)
{
    if((Uart4Wptr + 1) % USART4_BUFFER_LEN == Uart4Rptr)
    {
        return;
    }

    Uart4Buffer[Uart4Wptr] = ntemp;

    Uart4Wptr = (Uart4Wptr + 1) % USART4_BUFFER_LEN;
}
#endif

#if UART5_CONFIG_ENABLED > 0
void UART5_IRQHandler(void)
{
#if SYSTEM_SUPPORT_OS
    OSIntEnter();
#endif

    if(USART_GetITStatus(UART5, USART_IT_RXNE) != RESET)
    {
        uint8_t nTemp = USART_ReceiveData(UART5);
        USART_ClearITPendingBit(UART5, USART_IT_RXNE); 
        UART5_BufferWrite(nTemp);

    }

    if(USART_GetFlagStatus(UART5, USART_FLAG_ORE) == SET) 
    {
        USART_ReceiveData(UART5); 
        USART_ClearFlag(UART5, USART_FLAG_ORE);
    }

#if SYSTEM_SUPPORT_OS
    OSIntExit();
#endif
}
u8 UART5_BufferRead(u8 *data)
{
    if(Uart5Rptr == Uart5Wptr) 
    {
        return 0;
    }

    *data = Uart5Buffer[Uart5Rptr];
		
    Uart5Rptr = (Uart5Rptr + 1) % USART5_BUFFER_LEN;
    return 1;
}
void UART5_BufferWrite(u8 ntemp)
{
    if((Uart5Wptr + 1) % USART5_BUFFER_LEN == Uart5Rptr)
    {
        return;
    }

    Uart5Buffer[Uart5Wptr] = ntemp;

    Uart5Wptr = (Uart5Wptr + 1) % USART5_BUFFER_LEN;
}
#endif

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
    if(flagEnableDebug != 0)
    {
        while(*str != '\0')
        {
            USART_SendByte(PC_DEBUG, *str++);
        }
    }
}
//******************************************************************************************************************************************//
void IAP_Program_FlashData(u16 data)
{
    FLASH_Unlock();//flash上锁
    FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);//清除flash相关标志位
    FLASH_ProgramHalfWord(flashwptr, data); //烧写u16数据
    flashwptr = flashwptr + 2;//移动烧写地址
    FLASH_Lock();//flash解锁
}
void IAP_Start_Program_Flash(u8 data)
{
    switch(write_flash_data_bit)
    {
        case 0:
            datalow = data; //接收低字节数据
            write_flash_data_bit = 1;
            break;

        case 1:
            datahigh = data; //接收高字节数据
            write_flash_data_bit = 0;
            IAP_Program_FlashData(((u16)(datalow)) | ((u16)(datahigh << 8)));
            break;

        default:
            break;
    }
}
//******************************************************************************************************************************************//
void IAP_Erase_APP1_Flash(void)
{
    u16 eraseCounter = 0;
    u16 nbrOfPage = 0;
    nbrOfPage = (u32)(APP_FLASH_SIZE) / PAGE_SIZE; //计算page数
    FLASH_Unlock(); //解除flash擦写锁定
    FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);//清除flash相关标志位

    for(eraseCounter = 0; eraseCounter < nbrOfPage; eraseCounter++)//开始擦除
    {
        FLASH_ErasePage(FLASH_APP1_ADDRESS + (eraseCounter * PAGE_SIZE));//擦除
    }

    FLASH_Lock();//flash擦写锁定
}
void IAP_Start_Program_Flash_Init1(void)
{
    u8 blockNum = (u8)(FLASH_APP1_ADDRESS - FLASH_IAP_ADDRESS) >> 12;   //计算flash块
    u32 UserMemoryMask = ((u32)(~((1 << blockNum) - 1)));//计算掩码
    IAP_Erase_APP1_Flash();
    write_flash_data_bit = 0;
    datalow = 0;
    datahigh = 0;
    flashwptr = FLASH_APP1_ADDRESS;

    //查看块所在区域是否写保护
    if((FLASH_GetWriteProtectionOptionByte() & UserMemoryMask) != UserMemoryMask)
    {
        FLASH_EraseOptionBytes();  //关闭写保护
    }
}
void IAP_JumpToApp1(void)
{
    if(((*(__IO u32 *)FLASH_APP1_ADDRESS) & 0x2FFE0000) == 0x20000000)//有升级代码，IAP_ADDR地址处理应指向主堆栈区，即0x20000000
    {
        JumpAddress = *(__IO u32 *)(FLASH_APP1_ADDRESS + 4);//获取复位地址
        Jump_To_Application = (pFunction)JumpAddress;//函数指针指向复位地址
        __set_MSP(*(__IO u32*)FLASH_APP1_ADDRESS);  //设置主堆栈指针MSP指向升级机制APP_ADDRESS
        Jump_To_Application();  //跳转到升级代码处
    }
}
//******************************************************************************************************************************************//
void IAP_Erase_APP2_Flash(void)
{
    u16 eraseCounter = 0;
    u16 nbrOfPage = 0;
    nbrOfPage = (u32)(APP_FLASH_SIZE) / PAGE_SIZE; //计算page数
    FLASH_Unlock(); //解除flash擦写锁定
    FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);//清除flash相关标志位

    for(eraseCounter = 0; eraseCounter < nbrOfPage; eraseCounter++)//开始擦除
    {
        FLASH_ErasePage(FLASH_APP2_ADDRESS + (eraseCounter * PAGE_SIZE));//擦除
    }

    FLASH_Lock();//flash擦写锁定
}
void IAP_Start_Program_Flash_Init2(void)
{
    u8 blockNum = (u8)(FLASH_APP2_ADDRESS - FLASH_IAP_ADDRESS) >> 12;   //计算flash块
    u32 UserMemoryMask = ((u32)(~((1 << blockNum) - 1)));//计算掩码
    IAP_Erase_APP2_Flash();
    write_flash_data_bit = 0;
    datalow = 0;
    datahigh = 0;
    flashwptr = FLASH_APP2_ADDRESS;

    //查看块所在区域是否写保护
    if((FLASH_GetWriteProtectionOptionByte() & UserMemoryMask) != UserMemoryMask)
    {
        FLASH_EraseOptionBytes();  //关闭写保护
    }
}
void IAP_JumpToApp2(void)
{
    if(((*(__IO u32 *)FLASH_APP2_ADDRESS) & 0x2FFE0000) == 0x20000000)//有升级代码，IAP_ADDR地址处理应指向主堆栈区，即0x20000000
    {	
				JumpAddress = *(__IO u32 *)(FLASH_APP2_ADDRESS + 4);
				Jump_To_Application = (pFunction)JumpAddress;
				__set_MSP(*(__IO u32*)FLASH_APP2_ADDRESS);
				Jump_To_Application(); 
		}
}
//******************************************************************************************************************************************//
//void read_Upgrade_total(void)//读取total
//{
//	  memset(andrdat.total, 0, sizeof(andrdat.total));
//    andrdat.total_len = AT24CXX_ReadOneByte(EEADDR_TOTAL_len);	
//    AT24CXX_Read(EEADDR_TOTAL, (u8*)andrdat.total, andrdat.total_len);	
//}
void Send_to_Adriod(char *json,u16 len)
{
   u16 i;

  memset(andrdat.SendMsg,0,sizeof(andrdat.SendMsg));

	strncat(&andrdat.SendMsg[0],json,len);
	
  for(i=0;i<len;i++)
	{
	   USART_SendByte(toANDROID_USART,andrdat.SendMsg[i]);
	}		
}
//******************************************************************************************************************************************//


