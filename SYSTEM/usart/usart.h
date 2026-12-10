#ifndef __USART_H
#define __USART_H
#include "stdio.h"	
#include "include.h"
/***********************************************************************/
//串口接收队列缓存长度
#define USART2_BUFFER_LEN                       200
/***********************************************************************/
//定义配置使能
#define USART2_CONFIG_ENABLED                (1)
/***********************************************************************/
//定义串口波特率
#define USART2_BAUDRATE                       115200
/***********************************************************************/
//串口功能定义
#define toPC_DEBUG            USART2
/***********************************************************************/
void USART_SendByte(USART_TypeDef* USARTx, uint8_t byte);
void USART_SendBytes(USART_TypeDef* USARTx, uint8_t *str, uint16_t len);
void USART_DEBUG(char* str);
/***********************************************************************/
void Send_CMD(USART_TypeDef* USARTx, u8 ADDR, u8 CMD);
void Send_CMD_DAT(USART_TypeDef* USARTx, u8 ADDR, u8 CMD, char *dat, u16 dat_len);
void Send_to_Adriod(char * json,u16 len);
/***********************************************************************/
#if USART2_CONFIG_ENABLED > 0
extern u8 Usart2Buffer[USART2_BUFFER_LEN];
extern u16 Usart2Wptr ;
extern u16 Usart2Rptr ;
void USART2_BufferWrite(u8 ntemp);
u8 USART2_BufferRead(u8 *data);
#endif
void uart_init(u32 bound);
void USB_CMD(void);
#endif


