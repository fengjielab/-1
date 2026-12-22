#ifndef __HALL_ADC_H
#define __HALL_ADC_H
#include "include.h"

extern u16 adc_sensor_1;
extern u16 adc_sensor_2;
extern u16 adc_sensor_3;

extern volatile uint8_t cun_target_mmhg, guan_target_mmhg, chi_target_mmhg;
void Hall_UpdatePressures(void);

void Hall_ADC1_Init(void);
void Hall_ADC1_Stop(void);
#endif
