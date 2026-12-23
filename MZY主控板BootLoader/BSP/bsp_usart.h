#ifndef __BSP_USART_H
#define __BSP_USART_H
#include "main.h"
/***********************************************************************/
//串口接收队列缓存长度
#define USART1_BUFFER_LEN                       500
#define USART2_BUFFER_LEN                       500
#define USART3_BUFFER_LEN                       500
#define USART4_BUFFER_LEN                       500
#define USART5_BUFFER_LEN                       500
/***********************************************************************/
//定义配置使能
#define USART1_CONFIG_ENABLED                (1)
#define USART2_CONFIG_ENABLED                (1)
#define USART3_CONFIG_ENABLED                (1)
#define UART4_CONFIG_ENABLED                 (1)
#define UART5_CONFIG_ENABLED                 (1)
//定义串口波特率
#define USART1_BAUDRATE                       115200
#define USART2_BAUDRATE                       115200
#define USART3_BAUDRATE                       115200
#define UART4_BAUDRATE                        115200
#define UART5_BAUDRATE                        115200
//串口功能定义
#define PC_DEBUG              USART1
#define toANDROID_USART       USART3
/**********************************************************/
#if defined (STM32F10X_MD) || defined (STM32F10X_MD_VL)
#define PAGE_SIZE                         (0x400)    // 1 Kbyte
#define FLASH_SIZE                        (0x20000)  // 128 KBytes
#elif defined STM32F10X_CL
#define PAGE_SIZE                         (0x800)    // 2 Kbytes
#define FLASH_SIZE                        (0x40000)  // 256 KBytes
#elif defined STM32F10X_HD || defined (STM32F10X_HD_VL)
#define PAGE_SIZE                         (0x800)    // 2 Kbytes
#define FLASH_SIZE                        (0x80000)  // 512 KBytes
#elif defined STM32F10X_XL
#define PAGE_SIZE                         (0x800)    // 2 Kbytes
#define FLASH_SIZE                        (0x100000) // 1 MByte
#endif
/**********************************************************/
#define FLASH_IAP_ADDRESS                  0x8000000    //IAP起始地址
#define FLASH_APP1_ADDRESS                 0x8003000    //APP1起始地址
#define FLASH_APP2_ADDRESS                 0x8017000    //APP2起始地址
/***************************************************/
#define APP_FLASH_SIZE                     (0x14000)     // APP空间大小,80 KBytes
/**********************************************************/
void IAP_Write_UpdateFLAG(void);
bool IAP_Read_UpdateFLAG(void);
void IAP_Reset_UpdateFLAG(void);
void IAP_Start_Program_Flash(u8 data);
void IAP_Program_FlashData(u16 data);
void IAP_Start_Program_Flash_Init1(void);
void IAP_Start_Program_Flash_Init2(void);
void IAP_Erase_APP1_Flash(void);
void IAP_Erase_APP2_Flash(void);
void IAP_JumpToApp1(void);
void IAP_JumpToApp2(void);
/**********************************************************///free
void IAP_Erase_FREE_Flash(void);
void IAP_Start_Program_Flash_Init3(void);
/**********************************************************/
void read_Upgrade_total(void);//读取total
void Send_to_Adriod(char * json,u16 len);
/**********************************************************/
void USART_SendByte(USART_TypeDef* USARTx, uint8_t byte);
void USART_SendBytes(USART_TypeDef* USARTx, uint8_t *str, uint16_t len);
void USART_DEBUG(char* str);
/**********************************************************/
#if USART1_CONFIG_ENABLED > 0
extern u8 Usart1Buffer[USART1_BUFFER_LEN];
extern u16 Usart1Wptr ;
extern u16 Usart1Rptr ;
void USART1_BufferWrite(u8 ntemp);
u8 USART1_BufferRead(u8 *data);
#endif
#if USART2_CONFIG_ENABLED > 0
extern u8 Usart2Buffer[USART2_BUFFER_LEN];
extern u16 Usart2Wptr ;
extern u16 Usart2Rptr ;
void USART2_BufferWrite(u8 ntemp);
u8 USART2_BufferRead(u8 *data);
#endif
#if USART3_CONFIG_ENABLED > 0
extern u8 Usart3Buffer[USART3_BUFFER_LEN];
extern u16 Usart3Wptr ;
extern u16 Usart3Rptr ;
void USART3_BufferWrite(u8 ntemp);
u8 USART3_BufferRead(u8 *data);
#endif
#if UART4_CONFIG_ENABLED > 0
extern u8 Uart4Buffer[USART4_BUFFER_LEN];
extern u16 Uart4Wptr ;
extern u16 Uart4Rptr ;
u8 UART4_BufferRead(u8 *data);
void UART4_BufferWrite(u8 ntemp);
#endif
#if UART5_CONFIG_ENABLED > 0
extern u8 Uart5Buffer[USART5_BUFFER_LEN];
extern u16 Uart5Wptr ;
extern u16 Uart5Rptr ;
u8 UART5_BufferRead(u8 *data);
void UART5_BufferWrite(u8 ntemp);
#endif
#endif  //_BSP_USART_H


