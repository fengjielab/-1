#include "key.h"



void KEY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC,ENABLE);

//	  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 ;    //left   middle       
//    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;           
//    GPIO_Init(GPIOC, &GPIO_InitStructure); 	
//	  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 ;                 //right    
//    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;           
//    GPIO_Init(GPIOB, &GPIO_InitStructure); 	
}

void Key_left_Scan(u8 mode)
{
    static u8 key1_up = 1;

    if(mode)
    {
        key1_up = 1;
    }

    if(key1_up && (FB_left_key == 0))
    {
        Delay_ms(20);
        key1_up = 0;

        if(FB_left_key == 0)
        {    
					  printf("◊Û ÷\r\n");

        }
    }
    else if(FB_left_key == 1)
    {
        key1_up = 1;
    }
}
void Key_middle_Scan(u8 mode)
{
    static u8 key2_up = 1;

    if(mode)
    {
        key2_up = 1;
    }

    if(key2_up && (FB_middle_key == 0))
    {
        Delay_ms(20);
        key2_up = 0;

        if(FB_middle_key == 0)
        {    
	
        }
    }
    else if(FB_middle_key == 1)
    {
        key2_up = 1;
    }
}
void Key_right_Scan(u8 mode)
{
    static u8 key3_up = 1;

    if(mode)
    {
        key3_up = 1;
    }

    if(key3_up && (FB_right_key == 0))
    {
        Delay_ms(20);
        key3_up = 0;

        if(FB_right_key == 0)
        {   
            printf("”“ ÷\r\n");					

        }
    }
    else if(FB_right_key == 1)
    {
        key3_up = 1;
    }
}