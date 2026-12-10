#ifndef __MOTOR_H
#define __MOTOR_H
#include "include.h"

#define Max_Pulse   90000

#define Motor_Speed       169
#define Motor_Pid_Speed   199
/*******************************************************************/
#define FB_motor_1_zero       GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_11)//触发24V 常态0V
#define FB_motor_2_zero       GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_10)//触发24V 常态0V
#define FB_motor_3_zero       GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_9)//触发24V 常态0V
/*******************************************************************/
//电机1 正转/反转
#define Motor1_Forward()  PDout(7) = 0; 
#define Motor1_Reverse()  PDout(7) = 1; 
/*******************************************************************/
//电机2 正转/反转
#define Motor2_Forward()  PDout(6) = 0; 
#define Motor2_Reverse()  PDout(6) = 1; 
/*******************************************************************/
//电机3 正转/反转
#define Motor3_Forward()  PCout(9) = 0; 
#define Motor3_Reverse()  PCout(9) = 1; 
/*******************************************************************/

typedef struct
{		
    u8 i;
    char *ppulse	;         //pulse
    char *ppulsetail	;
    char  pulses[5];
    unsigned char pulselen;			
    unsigned int pulse_val;

	  u32 motor_1_now;   //当前坐标脉冲数 
    u32 motor_2_now;   //当前坐标脉冲数
    u32 motor_3_now;   //当前坐标脉冲数
	
    u32 motor_1_target;   //目标坐标脉冲数 
    u32 motor_2_target;   //目标坐标脉冲数    
    u32 motor_3_target;   //目标坐标脉冲数 
	
    u8 motor_1_ok;
    u8 motor_2_ok;
    u8 motor_3_ok;	
	
    u32 motor_1_pwm_step;
    u32 motor_1_total;   //总脉冲数  
    u32 motor_2_pwm_step;
    u32 motor_2_total;   //总脉冲数  
    u32 motor_3_pwm_step;
    u32 motor_3_total;   //总脉冲数  	
		
}MOVE;
extern MOVE move;

void Motor_Init(void);
void Motor_Home_All(void);
//**********************************************************************************************************************************************************************//
void PWM_Init_motor_1(u16 arr, u16 psc);
//**********************************************************************************************************************************************************************//
void PWM_Init_motor_2(u16 arr, u16 psc);
//**********************************************************************************************************************************************************************//
void PWM_Init_motor_3(u16 arr, u16 psc);
//**********************************************************************************************************************************************************************//
void motor_1_PWM_Output(u32 pwm);
void motor_2_PWM_Output(u32 pwm);
void motor_3_PWM_Output(u32 pwm);
//**********************************************************************************************************************************************************************//
void motor_1_Enable(void);
void motor_2_Enable(void);
void motor_3_Enable(void);
//**********************************************************************************************************************************************************************//
void motor_1_Disable(void);
void motor_2_Disable(void);
void motor_3_Disable(void);



#endif
