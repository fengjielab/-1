#ifndef __ADC_DMA_H
#define __ADC_DMA_H
#include "include.h"


#define   Coefficient    2.1

//通道	引脚                   ADC[]
//IN0	  PA0     ADC3    波形2    0
//IN1	  PA1     ADC5    波形3    1
//IN2	  PA2
//IN3	  PA3
//IN4	  PA4
//IN5	  PA5
//IN6	  PA6
//IN7	  PA7
//IN8	  PB0
//IN9	  PB1
//IN10	PC0     ADC2    压力1    2
//IN11	PC1     ADC4    压力2    3
//IN12	PC2     ADC6    压力3    4
//IN13	PC3     ADC1    波形1    5
//IN14	PC4
//IN15	PC5

// 函数声明

void ADC1_Init(void);
void Get_Waveform_All(void);
void Get_Pressure_init(void);
void Get_Pressure_Real(void);

uint32_t ADC_Pressure_init0(uint32_t newData);
uint32_t ADC_Pressure_init1(uint32_t newData);
uint32_t ADC_Pressure_init2(uint32_t newData);

// 外部变量声明
extern uint16_t ADC1_ConvertedValue[6];  // ADC1 结果

extern uint16_t Waveform_sensor_1,Waveform_sensor_2,Waveform_sensor_3;
extern uint16_t Pressure_sensor_1,Pressure_sensor_2,Pressure_sensor_3;
extern uint16_t initial_ad_sensor_1,initial_ad_sensor_2,initial_ad_sensor_3;
extern uint16_t real_Pressure_sensor_1,real_Pressure_sensor_2,real_Pressure_sensor_3;
extern u8 enable_Pressure;
extern u8 enable_Waveform;
extern u8 enable_Pressure_init;


#endif


