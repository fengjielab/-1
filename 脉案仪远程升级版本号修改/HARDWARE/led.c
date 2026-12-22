#include "led.h"

void LED_Init(void)
{
    GPIO_InitTypeDef gpio;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
	  //RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);
    LED1_OFF();
    gpio.GPIO_Pin = LED1_PIN;
    gpio.GPIO_Mode = GPIO_Mode_Out_PP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LED1_PORT, &gpio);
}
