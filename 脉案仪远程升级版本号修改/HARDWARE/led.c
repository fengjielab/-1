#include "led.h"

/* YQ2 J9 pins 4..7. High at the MCU enables the low-side driver. */
#define REMOTE_BUSY_PIN  GPIO_Pin_10  /* PC10 */
#define REMOTE_MODE_PIN  GPIO_Pin_11  /* PC11 */
#define TEACH_BUSY_PIN   GPIO_Pin_12  /* PC12 */
#define TEACH_MODE_PIN   GPIO_Pin_0   /* PD0  */
#define BUSY_TOGGLE_MS   500U

void LED_Init(void)
{
    GPIO_InitTypeDef gpio;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD, ENABLE);

    gpio.GPIO_Mode = GPIO_Mode_Out_PP;
    gpio.GPIO_Speed = GPIO_Speed_2MHz;
    gpio.GPIO_Pin = REMOTE_MODE_PIN | REMOTE_BUSY_PIN | TEACH_BUSY_PIN;
    GPIO_ResetBits(GPIOC, gpio.GPIO_Pin);
    GPIO_Init(GPIOC, &gpio);

    gpio.GPIO_Pin = LED1_PIN | TEACH_MODE_PIN;
    GPIO_ResetBits(GPIOD, gpio.GPIO_Pin);
    GPIO_Init(GPIOD, &gpio);
}

void PanelLED_Update(uint8_t mode, uint8_t running, uint32_t now_ms)
{
    static uint8_t last_mode = 0xFFU;
    static uint8_t last_running;
    static uint8_t busy_on;
    static uint32_t last_toggle;

    if (mode != last_mode || running != last_running)
    {
        last_mode = mode;
        last_running = running;
        busy_on = running;
        last_toggle = now_ms;
        GPIO_WriteBit(GPIOC, REMOTE_MODE_PIN, mode == MODE_REMOTE ? Bit_SET : Bit_RESET);
        GPIO_WriteBit(GPIOD, TEACH_MODE_PIN, mode == MODE_TEACH ? Bit_SET : Bit_RESET);
    }
    else if (running && (uint32_t)(now_ms - last_toggle) >= BUSY_TOGGLE_MS)
    {
        busy_on = !busy_on;
        last_toggle = now_ms;
    }
    else
        return;

    GPIO_WriteBit(GPIOC, REMOTE_BUSY_PIN, busy_on && mode == MODE_REMOTE ? Bit_SET : Bit_RESET);
    GPIO_WriteBit(GPIOC, TEACH_BUSY_PIN, busy_on && mode == MODE_TEACH ? Bit_SET : Bit_RESET);
}
