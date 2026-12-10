#include "motor.h"

MOVE move;

//**********************************************************************************************************************************************************************//
void PWM_Init_motor_1(u16 arr, u16 psc)//功能：TIM4直接输出PWM波
{
    TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
    TIM_OCInitTypeDef  TIM_OCInitStructure;
    GPIO_InitTypeDef GPIO_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
	
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE); 

	  //初始化GPIO
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;           //复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);            
    //初始化TIM1
    TIM_TimeBaseStructure.TIM_Period = arr;                         //设置在下一个更新事件装入活动的自动重装载寄存器周期的值
    TIM_TimeBaseStructure.TIM_Prescaler = psc;                      //设置用来作为TIMx时钟频率除数的预分频值
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;                    //设置时钟分割
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;     //TIM向上计数模式
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);

    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM2;               //选择定时器模式:TIM脉冲宽度调制模式1
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;   //比较输出使能
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;        //输出极性:TIM输出比较极性低
    TIM_OCInitStructure.TIM_Pulse = arr / 2;                        //设置占空比为50%
    TIM_OC4Init(TIM4, &TIM_OCInitStructure);

    NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;  //TIM2中断
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;  //先占优先级1级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;  //从优先级3级
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
    NVIC_Init(&NVIC_InitStructure);  //根据NVIC_InitStruct中指定的参数初始化外设NVIC寄存器
    TIM_ITConfig(TIM4, TIM_IT_Update, ENABLE); //使能指定的TIM3中断,允许更新中断	

    TIM_OC4PreloadConfig(TIM4, TIM_OCPreload_Enable);    //使能TIM1在CCR1上的预装载寄存器
    TIM_ARRPreloadConfig(TIM4,ENABLE);

    TIM_CtrlPWMOutputs(TIM4, ENABLE);  

    TIM_Cmd(TIM4, DISABLE);  
}
//**********************************************************************************************************************************************************************//
void PWM_Init_motor_2(u16 arr, u16 psc)//功能：TIM2直接输出PWM波
{
    TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
    TIM_OCInitTypeDef  TIM_OCInitStructure;
    GPIO_InitTypeDef GPIO_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
	
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE); 
    GPIO_PinRemapConfig(GPIO_FullRemap_TIM2, ENABLE);         //Timer2完全重影像	
	  GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);  //关闭JTAG因为要使用PB3和PB4
	  //初始化GPIO
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;           //复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);            
    //初始化TIM2
    TIM_TimeBaseStructure.TIM_Period = arr;                         //设置在下一个更新事件装入活动的自动重装载寄存器周期的值
    TIM_TimeBaseStructure.TIM_Prescaler = psc;                      //设置用来作为TIMx时钟频率除数的预分频值
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;                    //设置时钟分割
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;     //TIM向上计数模式
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);

    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM2;               //选择定时器模式:TIM脉冲宽度调制模式1
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;   //比较输出使能
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;        //输出极性:TIM输出比较极性低
    TIM_OCInitStructure.TIM_Pulse = arr / 2;                        //设置占空比为50%
    TIM_OC2Init(TIM2, &TIM_OCInitStructure);
		
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;  //TIM2中断
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;  //先占优先级1级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;  //从优先级3级
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
    NVIC_Init(&NVIC_InitStructure);  //根据NVIC_InitStruct中指定的参数初始化外设NVIC寄存器
				

    TIM_OC2PreloadConfig(TIM2, TIM_OCPreload_Enable);    //使能TIM1在CCR2上的预装载寄存器
	  TIM_ARRPreloadConfig(TIM2,ENABLE);

		
    TIM_Cmd(TIM2, DISABLE);  //使能TIM2
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE); //使能指定的TIM3中断,允许更新中断
}
//**********************************************************************************************************************************************************************//
void PWM_Init_motor_3(u16 arr, u16 psc)//功能：TIM1直接输出PWM波
{
    TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
    TIM_OCInitTypeDef  TIM_OCInitStructure;
    GPIO_InitTypeDef GPIO_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
	  
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE); 
    GPIO_PinRemapConfig(GPIO_PartialRemap_TIM1, ENABLE); 
	  //初始化GPIO
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;           //复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);            
    //初始化TIM1
    TIM_TimeBaseStructure.TIM_Period = arr;                         //设置在下一个更新事件装入活动的自动重装载寄存器周期的值
    TIM_TimeBaseStructure.TIM_Prescaler = psc;                      //设置用来作为TIMx时钟频率除数的预分频值
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;                    //设置时钟分割
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;     //TIM向上计数模式
	  TIM_TimeBaseStructure.TIM_RepetitionCounter=0;
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);
	
	  TIM_InternalClockConfig(TIM1);
    TIM_OCStructInit(&TIM_OCInitStructure);
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM2;               //选择定时器模式:TIM脉冲宽度调制模式1
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;   //比较输出使能
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;        //输出极性:TIM输出比较极性低
    TIM_OCInitStructure.TIM_Pulse = arr / 2;                        //设置占空比为50%
    TIM_OC1Init(TIM1, &TIM_OCInitStructure);

    NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;  //TIM2中断
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;  //先占优先级1级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;  //从优先级3级
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
    NVIC_Init(&NVIC_InitStructure);  //根据NVIC_InitStruct中指定的参数初始化外设NVIC寄存器
    TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE); //使能指定的TIM3中断,允许更新中断	

    TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);    //使能TIM1在CCR1上的预装载寄存器
    TIM_ARRPreloadConfig(TIM1,ENABLE);

    TIM_CtrlPWMOutputs(TIM1, ENABLE);  

    TIM_Cmd(TIM1, DISABLE);  
}
//**********************************************************************************************************************************************************************//
void TIM4_IRQHandler(void)  
{
    
    if(TIM_GetITStatus(TIM4, TIM_IT_Update) != RESET)  //检查指定的TIM中断发生与否:TIM 中断源
    {						
        TIM_ClearITPendingBit(TIM4, TIM_IT_Update);

        if(move.motor_1_pwm_step==move.motor_1_total)
        {
             TIM_Cmd(TIM4, DISABLE);
             move.motor_1_ok=1;
        }
        if(flag_findPulse)
				{
					 if(move.motor_1_pwm_step>=Max_Pulse)
					 {	
							usb_send_outstep();	
							__disable_irq();
							NVIC_SystemReset();//复位
					 }
				}
				
        if(move.motor_1_now>=Max_Pulse)
				{	
							usb_send_outstep();							
							__disable_irq();
							NVIC_SystemReset();//复位											
        }
				
        move.motor_1_pwm_step++;  			
    }
}
void TIM2_IRQHandler(void)  
{
    if(TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)  //检查指定的TIM中断发生与否:TIM 中断源
    {						
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
			
        if(move.motor_2_pwm_step==move.motor_2_total)
        {
             TIM_Cmd(TIM2, DISABLE);
             move.motor_2_ok=1;
        }
        if(flag_findPulse)
				{
						if(move.motor_2_pwm_step>=Max_Pulse)
						{	
							usb_send_outstep();
							__disable_irq();
							NVIC_SystemReset();//复位
						}

				}				
        if(move.motor_2_now>=Max_Pulse)
				{	
							usb_send_outstep();
							__disable_irq();
							NVIC_SystemReset();//复位
        }			
				
        move.motor_2_pwm_step++;                                                 			
    }
}
void TIM1_UP_IRQHandler(void)  
{
    
    if(TIM_GetITStatus(TIM1, TIM_IT_Update) != RESET)  //检查指定的TIM中断发生与否:TIM 中断源
    {						
        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);

        if(move.motor_3_pwm_step==move.motor_3_total)
        {
             TIM_Cmd(TIM1, DISABLE);
             move.motor_3_ok=1;
        }
        if(flag_findPulse)
        {
						if(move.motor_3_pwm_step>=Max_Pulse)
						{	
							usb_send_outstep();
							__disable_irq();
							NVIC_SystemReset();//复位
						}

				}				
        if(move.motor_3_now>=Max_Pulse)
				{	
							usb_send_outstep();
							__disable_irq();
							NVIC_SystemReset();//复位
        }
				
        move.motor_3_pwm_step++;  			
    }
}
//**********************************************************************************************************************************************************************//
void motor_1_PWM_Output(u32 pwm)			
{
	  move.motor_1_ok=0;
		move.motor_1_pwm_step=0;
		move.motor_1_total=pwm;	
		
		PWM_Init_motor_1(199,71);								
		motor_1_Enable();             
}
void motor_2_PWM_Output(u32 pwm)			
{
	  move.motor_2_ok=0;
		move.motor_2_pwm_step=0;
		move.motor_2_total=pwm;	
		
		PWM_Init_motor_2(199,71);								
		motor_2_Enable();             
}
void motor_3_PWM_Output(u32 pwm)			
{
	  move.motor_3_ok=0;
		move.motor_3_pwm_step=0;
		move.motor_3_total=pwm;	
		
		PWM_Init_motor_3(199,71);								
		motor_3_Enable();              
}
//**********************************************************************************************************************************************************************//
void motor_1_Enable(void)			
{
    TIM_Cmd(TIM4, ENABLE);          
}
void motor_2_Enable(void)			
{
    TIM_Cmd(TIM2, ENABLE);         
}
void motor_3_Enable(void)			
{
    TIM_Cmd(TIM1, ENABLE);         
}
//**********************************************************************************************************************************************************************//
void motor_1_Disable(void)			
{
    TIM_Cmd(TIM4, DISABLE);          
}
void motor_2_Disable(void)			
{
    TIM_Cmd(TIM2, DISABLE);         
}
void motor_3_Disable(void)			
{
    TIM_Cmd(TIM1, DISABLE);         
}
//**********************************************************************************************************************************************************************//

void Motor_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD | RCC_APB2Periph_AFIO, ENABLE);	
    GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
	
	  //电机1方向
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;           //复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);  
    //电机2方向
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;           //复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);  	
    //电机3方向
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;           //复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure); 

	  //电机1使能
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;           //复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);  
    //电机2使能
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;           //复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);  	
    //电机3使能
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;           //复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure); 
		
		GPIO_ResetBits(GPIOD,GPIO_Pin_13 | GPIO_Pin_11);
		GPIO_ResetBits(GPIOB,GPIO_Pin_13);	
		
	  //FB_zero                         3            2             1
	  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11 ;           
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;           
    GPIO_Init(GPIOE, &GPIO_InitStructure); 			
}

// 电机回原点（上限位）
void Motor_Home_All(void)
{
   move.motor_1_pwm_step=0;
	 move.motor_2_pwm_step=0;
	 move.motor_3_pwm_step=0;
	
		flag_resetMotor=1;
		resetMotor_step=1;	
}



