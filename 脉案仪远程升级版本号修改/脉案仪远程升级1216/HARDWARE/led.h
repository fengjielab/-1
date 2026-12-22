#ifndef __LED_H
#define __LED_H
#include "include.h"

#define LED1_PORT GPIOD
#define LED1_PIN GPIO_Pin_1
#define LED1 PDout(1)
#define LED1_ON()       (LED1 = 1)
#define LED1_OFF()      (LED1 = 0)
#define LED1_SWITCH()   (LED1 = !GPIO_ReadOutputDataBit(LED1_PORT, LED1_PIN))

//ÂöÕïÒÇPE2-LED1 Âö°¸ÒÇPD1-LED1
/*#define LED1_PORT GPIOE
#define LED1_PIN GPIO_Pin_2
#define LED1 PEout(2)
#define LED1_ON()       (LED1 = 1)
#define LED1_OFF()      (LED1 = 0)
#define LED1_SWITCH()   (LED1 = !GPIO_ReadOutputDataBit(LED1_PORT, LED1_PIN))
*/
void LED_Init(void);
#endif
