#ifndef __KEY_H
#define __KEY_H
#include "include.h"


#define FB_right_key        GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_4)//
#define FB_middle_key      GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_5)//
#define FB_left_key       GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)//



void KEY_Init(void);
void Key_left_Scan(u8 mode);
void Key_middle_Scan(u8 mode);
void Key_right_Scan(u8 mode);

#endif
