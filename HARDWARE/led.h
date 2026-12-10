#ifndef __LED_H
#define __LED_H	 
#include "include.h"

#define LED1     PCout(7)
//LEDµÆÁÁ
#define LED1_ON()        (LED1 = 1)
//LEDµÆÃð
#define LED1_OFF()       (LED1 = 0)
#define LED1_SWITCH()   (GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_7)?LED1_OFF():LED1_ON())

//#define LED1     PEout(0)
////LEDµÆÁÁ
//#define LED1_ON()        (LED1 = 1)
////LEDµÆÃð
//#define LED1_OFF()       (LED1 = 0)
//#define LED1_SWITCH()   (GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_0)?LED1_OFF():LED1_ON())


void LED_Init(void);//³õÊ¼»¯

		 				    
#endif
