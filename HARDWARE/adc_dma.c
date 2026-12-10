#include "adc_dma.h"

#define   window_w    3

uint16_t Waveform_sensor_1,Waveform_sensor_2,Waveform_sensor_3;
uint16_t Pressure_sensor_1,Pressure_sensor_2,Pressure_sensor_3;
uint16_t initial_ad_sensor_1,initial_ad_sensor_2,initial_ad_sensor_3;
uint16_t real_Pressure_sensor_1,real_Pressure_sensor_2,real_Pressure_sensor_3;

uint16_t ADC1_ConvertedValue[6];  // ADC1 结果


u8 enable_Waveform=0;
u8 enable_Pressure=0;
u8 enable_Pressure_init=0;

void ADC1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    ADC_InitTypeDef  ADC_InitStructure;
    DMA_InitTypeDef  DMA_InitStructure;

    // 1. 开时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |RCC_APB2Periph_GPIOC | RCC_APB2Periph_ADC1, ENABLE);
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);

    // 2. PC3 → ADC3 通道3
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOC, &GPIO_InitStructure);	

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	
    // ===================== DMA1 通道1 → ADC1 =====================
    DMA_DeInit(DMA1_Channel1);
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&ADC1->DR;
    DMA_InitStructure.DMA_MemoryBaseAddr     = (uint32_t)ADC1_ConvertedValue;
    DMA_InitStructure.DMA_DIR                = DMA_DIR_PeripheralSRC;
    DMA_InitStructure.DMA_BufferSize         = 6;
    DMA_InitStructure.DMA_PeripheralInc      = DMA_PeripheralInc_Disable;
    DMA_InitStructure.DMA_MemoryInc          = DMA_MemoryInc_Enable;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
    DMA_InitStructure.DMA_MemoryDataSize     = DMA_MemoryDataSize_HalfWord;
    DMA_InitStructure.DMA_Mode               = DMA_Mode_Circular;
    DMA_InitStructure.DMA_Priority           = DMA_Priority_High;
    DMA_InitStructure.DMA_M2M                = DMA_M2M_Disable;
    DMA_Init(DMA1_Channel1, &DMA_InitStructure);
    DMA_Cmd(DMA1_Channel1, ENABLE);

    // ===================== ADC1 配置 =====================
    ADC_InitStructure.ADC_Mode             = ADC_Mode_Independent;
    ADC_InitStructure.ADC_ScanConvMode     = ENABLE;     // 单通道
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;    // 连续转换
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
    ADC_InitStructure.ADC_DataAlign        = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_NbrOfChannel     = 6;
    ADC_Init(ADC1, &ADC_InitStructure);

    ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_239Cycles5);
    ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 2, ADC_SampleTime_239Cycles5);
		
    ADC_RegularChannelConfig(ADC1, ADC_Channel_10, 3, ADC_SampleTime_239Cycles5);
    ADC_RegularChannelConfig(ADC1, ADC_Channel_11, 4, ADC_SampleTime_239Cycles5);
		ADC_RegularChannelConfig(ADC1, ADC_Channel_12, 5, ADC_SampleTime_239Cycles5);
		ADC_RegularChannelConfig(ADC1, ADC_Channel_13, 6, ADC_SampleTime_239Cycles5);
		
    ADC_DMACmd(ADC1, ENABLE);  // 开ADC DMA
    ADC_Cmd(ADC1, ENABLE);

    // 校准
    ADC_ResetCalibration(ADC1);
    while(ADC_GetResetCalibrationStatus(ADC1));
    ADC_StartCalibration(ADC1);
    while(ADC_GetCalibrationStatus(ADC1));

    ADC_SoftwareStartConvCmd(ADC1, ENABLE);
}

void Get_Waveform_All(void)
{
    Waveform_sensor_1  = (uint32_t)((ADC1_ConvertedValue[0] * 3300) / 4095);
    Waveform_sensor_2 = (uint32_t)((ADC1_ConvertedValue[5] * 3300) / 4095);
	  Waveform_sensor_3  = (uint32_t)((ADC1_ConvertedValue[1] * 3300) / 4095);
 
		if(flag_scanPulse)
		{	 
			 pulse_data.scan_data_1[scan_pre_num][scanPulse_count]=Waveform_sensor_1;      //寸
			 pulse_data.scan_data_2[scan_pre_num][scanPulse_count]=Waveform_sensor_2;      //关
			 pulse_data.scan_data_3[scan_pre_num][scanPulse_count]=Waveform_sensor_3;			//尺	

       usb_send_pulse_data(5,scan_pre_num+1,Waveform_sensor_1,Waveform_sensor_2,Waveform_sensor_3);			
		}
		if(flag_Best_cun_Pulse)
		{	 
			 //pulse_data.sensor_1_data[pulse_count]=Waveform_sensor_1;      //寸
			 
       usb_send_pulse_data(6,Best_cun_pre_num+1,Waveform_sensor_1,Waveform_sensor_2,Waveform_sensor_3);				
		}			
		if(flag_Best_guan_Pulse)
		{	 
			 
       usb_send_pulse_data(7,Best_guan_pre_num+1,Waveform_sensor_1,Waveform_sensor_2,Waveform_sensor_3);				
		}
		if(flag_Best_chi_Pulse)
		{	 
			 
       usb_send_pulse_data(8,Best_chi_pre_num+1,Waveform_sensor_1,Waveform_sensor_2,Waveform_sensor_3);				
		}		

		printf("%d \r\n",Waveform_sensor_2);
		
}

void Get_Pressure_init(void)
{
		 Pressure_sensor_1  = (uint32_t)((ADC1_ConvertedValue[2] * 3300) / 4095);

		 Pressure_sensor_2  = (uint32_t)((ADC1_ConvertedValue[3] * 3300) / 4095);

		 Pressure_sensor_3  = (uint32_t)((ADC1_ConvertedValue[4] * 3300) / 4095);
	
	  initial_ad_sensor_1=ADC_Pressure_init0(Pressure_sensor_1);
	  initial_ad_sensor_2=ADC_Pressure_init1(Pressure_sensor_2);
	  initial_ad_sensor_3=ADC_Pressure_init2(Pressure_sensor_3);	
	
	  if(initial_ad_sensor_1>10&&initial_ad_sensor_2>10&&initial_ad_sensor_3>10)
		{
			 printf("initial_ad_value  %d    %d    %d\r\n",initial_ad_sensor_1,initial_ad_sensor_2,initial_ad_sensor_3);
		   enable_Pressure_init=0;
		} 

	  
}
void Get_Pressure_Real(void)
{
     
		 Pressure_sensor_1  = (uint32_t)((ADC1_ConvertedValue[2] * 3300) / 4095);

		 Pressure_sensor_2  = (uint32_t)((ADC1_ConvertedValue[3] * 3300) / 4095);

		 Pressure_sensor_3  = (uint32_t)((ADC1_ConvertedValue[4] * 3300) / 4095);


	  if(initial_ad_sensor_1>Pressure_sensor_1)
		{
		   real_Pressure_sensor_1  = (uint32_t)(initial_ad_sensor_1-Pressure_sensor_1)/Coefficient;
		}
    else
		{
		   real_Pressure_sensor_1  = 0;
		}
		
	  if(initial_ad_sensor_2>Pressure_sensor_2)
		{
		   real_Pressure_sensor_2  = (uint32_t)(initial_ad_sensor_2-Pressure_sensor_2)/Coefficient;
		}
    else
		{
		   real_Pressure_sensor_2  = 0;
		}
		
	  if(initial_ad_sensor_3>Pressure_sensor_3)
		{
		   real_Pressure_sensor_3  = (uint32_t)(initial_ad_sensor_3-Pressure_sensor_3)/Coefficient;
		}
    else
		{
		   real_Pressure_sensor_3  = 0;
		}		
	//	printf("%d    %d    %d\r\n",Pressure_sensor_1,Pressure_sensor_2,Pressure_sensor_3);
   // printf("%d    %d    %d\r\n",real_Pressure_sensor_1,real_Pressure_sensor_2,real_Pressure_sensor_3);
} 

uint32_t ADC_Pressure_init0(uint32_t newData) 
{
    static uint8_t init_index0 = 0;
    static uint32_t init_sum0 = 0;
    
    init_sum0 += newData;
    init_index0++;
	
    if(init_index0>9)
		{
		   return init_sum0 / 10;  // 返回平均值
		}
		else
		{
		   return 0;
		} 
}

uint32_t ADC_Pressure_init1(uint32_t newData) 
{
    static uint8_t init_index1 = 0;
    static uint32_t init_sum1 = 0;
    
    init_sum1 += newData;
    init_index1++;
	
    if(init_index1>9)
		{
		   return init_sum1 / 10;  // 返回平均值
		}
		else
		{
		   return 0;
		} 
}
uint32_t ADC_Pressure_init2(uint32_t newData) 
{
    static uint8_t init_index2 = 0;
    static uint32_t init_sum2 = 0;
    
    init_sum2 += newData;
    init_index2++;
	
    if(init_index2>9)
		{
		   return init_sum2 / 10;  // 返回平均值
		}
		else
		{
		   return 0;
		} 
}


