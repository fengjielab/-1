#include "include.h"

u8 enable_mode=0;

u8 device_mode=0;  //0 远程传输模式   1  教学模式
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

 int main(void)
 {	
    u8 hall_sampling = 0;
    int bias1_zero, bias2_zero;

    SystemInit();
    SysTick_Init();	 

    DAC_SPI_Init();
    DAC1_Write(0);
    DAC2_Write(0);
    DAC3_Write(0);
    DAC1_Init();
    DAC1_SetValue(0);
    I2C1_Init();
    bias1_zero = MCP4725_TryWriteData(MCP4725_ADDR_DAC1, 0);
    bias2_zero = MCP4725_TryWriteData(MCP4725_ADDR_DAC2, 0);

    KEY_Init();
    LED_Init();
    uart_init(115200);

		USB_Port_Set(0); 	//USB先断开
		Delay_ms(700);
		USB_Port_Set(1);	//USB再次连接
		Set_USBClock();   
		USB_Interrupts_Config();    
		USB_Init();		 
	  
	  printf("我爱健康AI脉案仪\r\n");
			

    if (!bias1_zero && !MCP4725_TryWriteData(MCP4725_ADDR_DAC1, 0))
        printf("DAC1 bias zero write failed\r\n");
    if (!bias2_zero && !MCP4725_TryWriteData(MCP4725_ADDR_DAC2, 0))
        printf("DAC2 bias zero write failed\r\n");

    while(1)
    {
        USB_CMD();
        if (enable_mode == 1 && device_mode == 0)
        {
            if (!hall_sampling)
            {
                Hall_ADC1_Init();
                hall_sampling = 1;
            }
        }
        else if (hall_sampling)
        {
            Hall_ADC1_Stop();
            hall_sampling = 0;
        }
			
        if(systick_key_scan_flag) //10ms
        {
            systick_key_scan_flag=0;
            if (hall_sampling)
            {
                Hall_UpdatePressures();
                usb_send_pre_data(0x06, cun_target_mmhg, guan_target_mmhg, chi_target_mmhg);
            }
//            Key_left_Scan(0);	     
						
        }
			
        if(systick_led_switch_flag)//500ms
        {
            systick_led_switch_flag=0;
            LED1_SWITCH();	
        }
			
				if((enable_mode==1)&&(device_mode==0))
				{
						 DAC1_Write(shifted_wave_mv(MAKEWORD(recv_cun_L,recv_cun_H)));
						 DAC2_Write(shifted_wave_mv(MAKEWORD(recv_guan_L,recv_guan_H))); 
						 DAC3_Write(shifted_wave_mv(MAKEWORD(recv_chi_L,recv_chi_H)));
        }

				
	}
 }


