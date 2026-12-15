#include "hall_adc.h"

// YQ2: HALL_1_ADC, HALL_2_ADC, HALL_3_ADC -> DMA slots 0, 1, 2.

volatile uint16_t ADC1_ConvertedValue[3];  // ADC1 结果

u16 adc_sensor_1=0;
u16 adc_sensor_2=0;
u16 adc_sensor_3=0;

#define GUAN_ADC_INDEX        1U
#define BASELINE_SAMPLES     32U
#define STABLE_SAMPLES       20U   /* 200 ms at the 10 ms sampling interval. */

volatile uint16_t guan_baseline_adc;
volatile uint16_t guan_delta_adc;
volatile uint8_t guan_target_mmhg;

static uint8_t Guan_TargetFromDelta(uint16_t delta)
{
    if (delta >= 254U) return 150U;
    if (delta >= 161U) return 90U;
    if (delta >= 68U) return 30U;
    return 0U;
}

void Hall_UpdateGuanPressure(void)
{
    static uint32_t baseline_sum;
    static uint8_t baseline_count;
    static uint8_t candidate;
    static uint8_t stable_count;
    uint16_t raw = ADC1_ConvertedValue[GUAN_ADC_INDEX];
    uint8_t target;

    /* Keep the head released during startup. */
    if (baseline_count < BASELINE_SAMPLES)
    {
        baseline_sum += raw;
        if (++baseline_count == BASELINE_SAMPLES)
            guan_baseline_adc = (uint16_t)(baseline_sum / BASELINE_SAMPLES);
        return;
    }

    guan_delta_adc = (raw < guan_baseline_adc) ? guan_baseline_adc - raw : 0U;
    target = Guan_TargetFromDelta(guan_delta_adc);
    if (target != candidate)
    {
        candidate = target;
        stable_count = 0;
    }
    if (stable_count < STABLE_SAMPLES && ++stable_count == STABLE_SAMPLES)
        guan_target_mmhg = candidate;
}

void Hall_ADC1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    ADC_InitTypeDef  ADC_InitStructure;
    DMA_InitTypeDef  DMA_InitStructure;

    // 1. 开时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_ADC1, ENABLE);
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);

    RCC_ADCCLKConfig(RCC_PCLK2_Div6);  // 12 MHz with 72 MHz PCLK2.
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOC, &GPIO_InitStructure);	
	
    // ===================== DMA1 通道1 → ADC1 =====================
    DMA_DeInit(DMA1_Channel1);
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&ADC1->DR;
    DMA_InitStructure.DMA_MemoryBaseAddr     = (uint32_t)ADC1_ConvertedValue;
    DMA_InitStructure.DMA_DIR                = DMA_DIR_PeripheralSRC;
    DMA_InitStructure.DMA_BufferSize         = 3;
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
    ADC_InitStructure.ADC_ScanConvMode     = ENABLE;     // 三路霍尔
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;    // 连续转换
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
    ADC_InitStructure.ADC_DataAlign        = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_NbrOfChannel     = 3;
    ADC_Init(ADC1, &ADC_InitStructure);

    ADC_RegularChannelConfig(ADC1, ADC_Channel_11, 1, ADC_SampleTime_239Cycles5);
    ADC_RegularChannelConfig(ADC1, ADC_Channel_12, 2, ADC_SampleTime_239Cycles5);
		ADC_RegularChannelConfig(ADC1, ADC_Channel_13, 3, ADC_SampleTime_239Cycles5);

		
    ADC_DMACmd(ADC1, ENABLE);  // 开ADC DMA
    ADC_Cmd(ADC1, ENABLE);

    // 校准
    ADC_ResetCalibration(ADC1);
    while(ADC_GetResetCalibrationStatus(ADC1));
    ADC_StartCalibration(ADC1);
    while(ADC_GetCalibrationStatus(ADC1));

    ADC_SoftwareStartConvCmd(ADC1, ENABLE);
}

void Get_adc_All(void)
{
    adc_sensor_1  = (uint32_t)((ADC1_ConvertedValue[0] * 3300) / 4095);
    adc_sensor_2  = (uint32_t)((ADC1_ConvertedValue[1] * 3300) / 4095);
	  adc_sensor_3  = (uint32_t)((ADC1_ConvertedValue[2] * 3300) / 4095);

	  printf("%d  %d  %d\r\n",adc_sensor_1,adc_sensor_2,adc_sensor_3);
}

