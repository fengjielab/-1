#include "sys_tick.h"

volatile uint32_t SysTick_Cnt = 0;

volatile uint8_t systick_key_scan_flag;
volatile uint16_t systick_led_switch_flag;
volatile uint16_t systick_send_pre_flag;
void SysTick_Init(void)
{
    // 核心：72MHz / 1000 = 72000 → 1ms
    SysTick->LOAD = 72000 - 1;
    SysTick->VAL  = 0;
    
    // 配置：时钟源=AHB(72MHz) + 开启中断 + 使能SysTick
    SysTick->CTRL = 0x00000007; 
}

void Delay_ms(uint32_t ms)
{
    uint32_t now = SysTick_Cnt;
    while((SysTick_Cnt-now) < ms);
}
