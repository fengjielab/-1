#ifndef __IIC_BIAS_V_H
#define __IIC_BIAS_V_H
#include "include.h"

#define MCP4725_ADDR_DAC1   0x60    // A0=0
#define MCP4725_ADDR_DAC2   0x61    // A0=1

void I2C1_Init(void);
void MCP4725_WriteData(uint8_t addr, uint16_t data);
int MCP4725_TryWriteData(uint8_t addr, uint16_t data);

void DAC1_Init(void);
void DAC1_SetValue(uint16_t value);
void DAC1_SetVoltage(float voltage, float vref);
#endif
