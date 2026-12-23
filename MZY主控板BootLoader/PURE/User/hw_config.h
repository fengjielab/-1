#ifndef __HW_CONFIG_H
#define __HW_CONFIG_H

#include "boot.h"

/* USB 发送 FIFO 结构体(usb_endp.c 会用到) */
typedef struct
{
    uint8_t  buffer[USB_USART_TXFIFO_SIZE];
    uint16_t readptr;
    uint16_t writeptr;
} _usb_usart_fifo;

extern _usb_usart_fifo uu_txfifo;

/* USB 硬件配置 */
void Set_USBClock(void);
void USB_Interrupts_Config(void);
void USB_Port_Set(uint8_t enable);

/* USB 收发函数 */
void USB_USART_SendData(uint8_t data);
void UsbUsart_BufferWrite(uint8_t data);
uint8_t UsbUsart_BufferRead(uint8_t* data);

/* USB 库回调(usb_prop.c / usb_pwr.c 会调用, 需要提供) */
void USB_Cable_Config(FunctionalState NewState);
void Enter_LowPowerMode(void);
void Leave_LowPowerMode(void);
void Get_SerialNum(void);
uint8_t USART_Config(void);

#endif /* __HW_CONFIG_H */
