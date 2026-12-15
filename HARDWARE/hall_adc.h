#ifndef __HALL_ADC_H
#define __HALL_ADC_H
#include "include.h"

extern u16 adc_sensor_1;
extern u16 adc_sensor_2;
extern u16 adc_sensor_3;

extern volatile uint8_t guan_target_mmhg;
void Hall_UpdateGuanPressure(void);
void Hall_ADC1_Init(void);
#endif
