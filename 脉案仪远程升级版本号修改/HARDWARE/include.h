#ifndef __include_H
#define __include_H

#include  <stdio.h>
#include  <string.h>
#include  <ctype.h>
#include  <stdlib.h>
#include  <stdarg.h>
#include  <math.h>
/*****************************************************/
#include "stm32f10x.h"
#include "sys_tick.h"
#include "pulse_task.h"
#include "key.h"
#include "led.h"
#include "usb_lib.h"
#include "spi_dac.h"
#include "iic_bias_v.h"
#include "hall_adc.h"
/*****************************************************/
#include "usart.h"	
/*****************************************************/
#define   Prefix            "Pulse_detector"    //前缀，区分不同机型
#define   Version_Year       "26"       // year
#define   Version_Month      "06"      // month
#define   Version_Day        "11"      // day

#define   zkVersion_str                "Pulse_detector_20260611"
/*****************************************************/
#define MODE_REMOTE 0U
#define MODE_TEACH  1U

void Device_Stop(uint8_t next_mode);
void Device_StartRemote(void);
void Device_StartTeaching(uint8_t number);

extern u8 enable_mode;

extern u8 device_mode;  //0 远程传输模式   1  教学模式
extern u8 tech_num;    //教学模式编号  1~28 对应28种脉象

extern u8 recv_cun_H;
extern u8 recv_cun_L;
extern u8 recv_guan_H;
extern u8 recv_guan_L;
extern u8 recv_chi_H;
extern u8 recv_chi_L;

extern u8 flag_pulseTask;
extern u8 pulseTask_step;

extern u8 Finish_resetMotor_task;

extern u8 flag_resetMotor;
extern u8 resetMotor_step;



#define   HBYTE(a)               ((unsigned char)(((unsigned short)(a) >> 8) & 0xFF))
#define   LBYTE(a)               ((unsigned char)((unsigned short)(a)& 0xff))
#define   MAKEWORD(bLow, bHigh)   ((unsigned short)(((unsigned char)(bLow))|(((unsigned short)((unsigned char)(bHigh)))<<8)))
//位带操作
#define BITBAND(addr, bitnum) ((addr & 0xF0000000)+0x2000000+((addr &0xFFFFF)<<5)+(bitnum<<2))
#define MEM_ADDR(addr)  *((volatile unsigned long  *)(addr))
#define BIT_ADDR(addr, bitnum)   MEM_ADDR(BITBAND(addr, bitnum))

#define GPIOA_ODR_Addr    (GPIOA_BASE+12) //0x4001080C
#define GPIOB_ODR_Addr    (GPIOB_BASE+12) //0x40010C0C
#define GPIOC_ODR_Addr    (GPIOC_BASE+12) //0x4001100C
#define GPIOD_ODR_Addr    (GPIOD_BASE+12) //0x4001140C
#define GPIOE_ODR_Addr    (GPIOE_BASE+12) //0x4001180C
#define GPIOF_ODR_Addr    (GPIOF_BASE+12) //0x40011A0C
#define GPIOG_ODR_Addr    (GPIOG_BASE+12) //0x40011E0C

#define GPIOA_IDR_Addr    (GPIOA_BASE+8) //0x40010808
#define GPIOB_IDR_Addr    (GPIOB_BASE+8) //0x40010C08
#define GPIOC_IDR_Addr    (GPIOC_BASE+8) //0x40011008
#define GPIOD_IDR_Addr    (GPIOD_BASE+8) //0x40011408
#define GPIOE_IDR_Addr    (GPIOE_BASE+8) //0x40011808
#define GPIOF_IDR_Addr    (GPIOF_BASE+8) //0x40011A08
#define GPIOG_IDR_Addr    (GPIOG_BASE+8) //0x40011E08

#define PAout(n)   BIT_ADDR(GPIOA_ODR_Addr,n)       //输出
#define PAin(n)    BIT_ADDR(GPIOA_IDR_Addr,n)       //输入

#define PBout(n)   BIT_ADDR(GPIOB_ODR_Addr,n)
#define PBin(n)    BIT_ADDR(GPIOB_IDR_Addr,n)

#define PCout(n)   BIT_ADDR(GPIOC_ODR_Addr,n)
#define PCin(n)    BIT_ADDR(GPIOC_IDR_Addr,n)

#define PDout(n)   BIT_ADDR(GPIOD_ODR_Addr,n)
#define PDin(n)    BIT_ADDR(GPIOD_IDR_Addr,n)

#define PEout(n)   BIT_ADDR(GPIOE_ODR_Addr,n)
#define PEin(n)    BIT_ADDR(GPIOE_IDR_Addr,n)

#define PFout(n)   BIT_ADDR(GPIOF_ODR_Addr,n)
#define PFin(n)    BIT_ADDR(GPIOF_IDR_Addr,n)

#define PGout(n)   BIT_ADDR(GPIOG_ODR_Addr,n)
#define PGin(n)    BIT_ADDR(GPIOG_IDR_Addr,n)

#define APP_VERSION_H 0x01
#define APP_VERSION_M 0x00
#define APP_VERSION_L 0x00
#define APP_VERSION 0x010000//v1.0.0


#endif
