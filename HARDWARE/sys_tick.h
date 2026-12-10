#ifndef __SYSTICK_H
#define __SYSTICK_H
#include "include.h"

extern uint32_t SysTick_Cnt;
extern uint8_t systick_key_scan_flag;
extern uint16_t systick_led_switch_flag;
extern uint16_t systick_send_pre_flag;
void SysTick_Init(void);
void Delay_ms(uint32_t ms);

#endif
