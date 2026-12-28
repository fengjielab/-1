#include "include.h"

u8 enable_mode=0;

u8 device_mode=MODE_REMOTE;  //0 远程传输模式   1  教学模式
u8 tech_num=1;    //教学模式编号  1~28 对应28种脉象

u8 recv_cun_H=0;
u8 recv_cun_L=0;
u8 recv_guan_H=0;
u8 recv_guan_L=0;
u8 recv_chi_H=0;
u8 recv_chi_L=0;

u8 flag_pulseTask=0;
u8 pulseTask_step=0;

u8 Finish_resetMotor_task=0;

u8 flag_resetMotor=0;
u8 resetMotor_step=0;

uint16_t dac_val;

#define WAVE_OFFSET_MV 600U
#define DAC_FULL_SCALE_MV 3300U

static uint16_t shifted_wave_mv(uint16_t sample_mv)
{
    /* A zero command releases the output, including before the first frame. */
    if (sample_mv == 0U) return 0U;
    if (sample_mv >= DAC_FULL_SCALE_MV - WAVE_OFFSET_MV) return DAC_FULL_SCALE_MV;
    return (uint16_t)(sample_mv + WAVE_OFFSET_MV);
}

/* USB and the panel run in the main loop. Only commit a mode change
 * after both external bias DACs acknowledge zero. */
static uint8_t zero_pending;
static uint8_t standby_mode;
static uint32_t last_zero_ms;

static void clear_wave_frame(void)
{
    recv_cun_L = recv_cun_H = 0;
    recv_guan_L = recv_guan_H = 0;
    recv_chi_L = recv_chi_H = 0;
}

static void zero_bias(void)
{
    int first = MCP4725_TryWriteData(MCP4725_ADDR_DAC1, 0);
    int second = MCP4725_TryWriteData(MCP4725_ADDR_DAC2, 0);
    last_zero_ms = SysTick_Cnt;
    zero_pending = !(first && second);
    if (!zero_pending)
        device_mode = standby_mode;
}

void Device_Stop(uint8_t next_mode)
{
    uint8_t was_remote = enable_mode && device_mode == MODE_REMOTE;
    enable_mode = 0;
    clear_wave_frame();
    DAC1_Write(0);
    DAC2_Write(0);
    DAC3_Write(0);
    DAC1_SetValue(0);
    if (was_remote)
        Hall_ADC1_Stop();

    /* A repeated USB stop must not cancel a pending panel switch. */
    if (!zero_pending)
        standby_mode = next_mode;
    tech_num = 1;
    zero_bias();
    if (zero_pending)
        printf("Bias zero pending\r\n");
}

void Device_StartRemote(void)
{
    if (zero_pending || (enable_mode && device_mode == MODE_REMOTE))
        return;

    clear_wave_frame();
    if (!MCP4725_TryWriteData(MCP4725_ADDR_DAC1, 232) ||
        !MCP4725_TryWriteData(MCP4725_ADDR_DAC2, 227))
    {
        Device_Stop(device_mode);
        printf("Remote bias setup failed\r\n");
        return;
    }
    DAC1_SetVoltage(0.225, 3.3);
    Hall_ADC1_Init();
    device_mode = MODE_REMOTE;
    enable_mode = 1;
}

void Device_StartTeaching(uint8_t number)
{
    if (zero_pending || number < 1U || number > 28U)
        return;

    if (enable_mode && device_mode == MODE_REMOTE)
    {
        Device_Stop(MODE_TEACH);
        if (zero_pending)
            return;
    }
    /* Session indication only. No teaching wave playback in this version. */
    device_mode = MODE_TEACH;
    tech_num = number;
    enable_mode = 1;
}

static void panel_tick_10ms(void)
{
    uint8_t pressed = ModeKey_Pressed10ms();
    if (zero_pending)
    {
        if ((uint32_t)(SysTick_Cnt - last_zero_ms) >= 100U)
            zero_bias();
    }
    else if (pressed)
    {
        Device_Stop(device_mode == MODE_REMOTE ? MODE_TEACH : MODE_REMOTE);
    }
    PanelLED_Update(device_mode, enable_mode, SysTick_Cnt);
}

int main(void)
{
    SystemInit();
    SysTick_Init();

    DAC_SPI_Init();
    DAC1_Write(0);
    DAC2_Write(0);
    DAC3_Write(0);
    DAC1_Init();
    DAC1_SetValue(0);
    I2C1_Init();
    zero_bias();

    KEY_Init();
    LED_Init();
    PanelLED_Update(device_mode, enable_mode, SysTick_Cnt);
    uart_init(115200);

    USB_Port_Set(0); 	//USB先断开
    Delay_ms(700);
    USB_Port_Set(1);	//USB再次连接
    Set_USBClock();
    USB_Interrupts_Config();
    USB_Init();

    printf("我爱健康AI脉案仪\r\n");

    while (1)
    {
        USB_CMD();
        if (systick_key_scan_flag)
        {
            systick_key_scan_flag = 0;
            panel_tick_10ms();
            if (enable_mode && device_mode == MODE_REMOTE)
            {
                Hall_UpdatePressures();
                usb_send_pre_data(0x06, cun_target_mmhg, guan_target_mmhg, chi_target_mmhg);
            }
        }

        if (systick_led_switch_flag)
        {
            systick_led_switch_flag = 0;
            LED1_SWITCH();
        }

        if (enable_mode && device_mode == MODE_REMOTE)
        {
            DAC1_Write(shifted_wave_mv(MAKEWORD(recv_cun_L, recv_cun_H)));
            DAC2_Write(shifted_wave_mv(MAKEWORD(recv_guan_L, recv_guan_H)));
            DAC3_Write(shifted_wave_mv(MAKEWORD(recv_chi_L, recv_chi_H)));
        }
    }
}
