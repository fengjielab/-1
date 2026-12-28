#ifndef __LED_H
#define __LED_H
#include "include.h"

/* On-board status LED, independent of the J9 panel. */
#define LED1_PORT GPIOD
#define LED1_PIN GPIO_Pin_1
#define LED1 PDout(1)
#define LED1_ON()       (LED1 = 1)
#define LED1_OFF()      (LED1 = 0)
#define LED1_SWITCH()   (LED1 = !GPIO_ReadOutputDataBit(LED1_PORT, LED1_PIN))

void LED_Init(void);
void PanelLED_Update(uint8_t mode, uint8_t running, uint32_t now_ms);

#endif
