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
static u8 last_sent_cun, last_sent_guan, last_sent_chi;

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
    SystemInit();
    SysTick_Init();	 

    KEY_Init();
	  LED_Init();
	  Hall_ADC1_Init();
    DAC_SPI_Init();
	  I2C1_Init();
	  DAC1_Init();
    uart_init(115200);

		USB_Port_Set(0); 	//USB先断开
		Delay_ms(700);
		USB_Port_Set(1);	//USB再次连接
		Set_USBClock();   
		USB_Interrupts_Config();    
		USB_Init();		 
	  
	  printf("我爱健康AI脉案仪\r\n");
			

    //MCP4725_WriteData(MCP4725_ADDR_DAC1, 0);
    //MCP4725_WriteData(MCP4725_ADDR_DAC2, 0);
		
    //DAC1_SetVoltage(0, 3.3);

    while(1)
    {
			  USB_CMD();	
			
        if(systick_key_scan_flag) //10ms
        {
            systick_key_scan_flag=0;
            Hall_UpdatePressures();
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

            if (last_sent_cun != cun_target_mmhg || last_sent_guan != guan_target_mmhg ||
                last_sent_chi != chi_target_mmhg)
            {
                last_sent_cun = cun_target_mmhg;
                last_sent_guan = guan_target_mmhg;
                last_sent_chi = chi_target_mmhg;
                if (last_sent_cun || last_sent_guan || last_sent_chi)
                    usb_send_pre_data(0x06, last_sent_cun, last_sent_guan, last_sent_chi);
            }
        }
        else
        {
            last_sent_cun = last_sent_guan = last_sent_chi = 0;
        }

				
	}
 }


