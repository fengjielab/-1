#ifndef __SPI_DAC_H
#define __SPI_DAC_H
#include "include.h"


void DAC_SPI_Init(void);
void SPI1_Init(void);
void SPI2_Init(void);
void SPI3_Init(void);
void DAC1_Write(uint16_t value);
void DAC2_Write(uint16_t value);
void DAC3_Write(uint16_t value);

void Delay_us(uint32_t us);

#endif
