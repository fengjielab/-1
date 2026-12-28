#include "key.h"

/* YQ2 J9 pin 3 (WORK_MODE): a momentary switch to ground. */
#define MODE_KEY_PORT GPIOD
#define MODE_KEY_PIN  GPIO_Pin_4
#define DEBOUNCE_SAMPLES 3U

static uint8_t stable_pressed;
static uint8_t changed_samples;

void KEY_Init(void)
{
    GPIO_InitTypeDef gpio;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
    gpio.GPIO_Pin = MODE_KEY_PIN;
    gpio.GPIO_Mode = GPIO_Mode_IPU;
    gpio.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(MODE_KEY_PORT, &gpio);

    /* Require a stable release before accepting the first press. */
    stable_pressed = 1U;
    changed_samples = 0U;
}

uint8_t ModeKey_Pressed10ms(void)
{
    uint8_t pressed = (GPIO_ReadInputDataBit(MODE_KEY_PORT, MODE_KEY_PIN) == Bit_RESET);

    if (pressed == stable_pressed)
    {
        changed_samples = 0U;
        return 0U;
    }
    if (++changed_samples < DEBOUNCE_SAMPLES)
        return 0U;

    changed_samples = 0U;
    stable_pressed = pressed;
    return pressed;
}
