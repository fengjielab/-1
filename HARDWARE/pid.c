#include "pid.h"

PID_Controller pid_m1, pid_m2, pid_m3;

// 移动请求（主循环处理）
volatile int motor1_req_steps = 0;
volatile int motor2_req_steps = 0;
volatile int motor3_req_steps = 0;

u8 enable_PID_Control=0;


// PID稳定控制相关
u8  pressure_stable = 0;      // 压力稳定标志（1=已稳定）
u32 stable_start_tick = 0;    // 进入稳定窗口的起始时刻（ms）
u32 stable_duration = 500;    // 需要在目标范围内保持500ms才算稳定
u32 stable_timeout_tick = 0;    // 稳压超时计数
u32 stable_timeout = 5000;    // 稳压超时最大值
// 目标压力允许误差范围（绝对值，单位与传感器一致）
float pressure_tolerance = 3.0f;


void TIM3_PID_Init(u16 arr, u16 psc)  // 例如 arr=999, psc=7199 -> 100Hz
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

    TIM_TimeBaseStructure.TIM_Period = arr;
    TIM_TimeBaseStructure.TIM_Prescaler = psc;
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

    TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);

    // 设置中断优先级：应低于电机脉冲计数中断(TIM1/2/4)，但高于主循环
    NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;   // 较低抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    TIM_Cmd(TIM3, ENABLE);
}

void TIM3_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)
    {
        TIM_ClearITPendingBit(TIM3, TIM_IT_Update);

        // 仅在PID使能标志下运行（如进入压力保持阶段才置位）
        if (enable_PID_Control == 0) return;
				   
						// 如果已经判定稳定，就不再产生新的移动请求
						if (pressure_stable) return ;
						    
								int adj1 = PID_Compute(&pid_m1, real_Pressure_sensor_1);
								int adj2 = PID_Compute(&pid_m2, real_Pressure_sensor_2);
								int adj3 = PID_Compute(&pid_m3, real_Pressure_sensor_3);

								// 检查当前误差是否都在允许范围内
								u8 in_range = 1;
								if (fabs(pid_m1.setpoint - real_Pressure_sensor_1) > pressure_tolerance) in_range = 0;
								if (fabs(pid_m2.setpoint - real_Pressure_sensor_2) > pressure_tolerance) in_range = 0;
								if (fabs(pid_m3.setpoint - real_Pressure_sensor_3) > pressure_tolerance) in_range = 0;
                
								if (in_range)
								{
										// 首次进入容差范围，记录时刻
										if (stable_start_tick == 0)
												stable_start_tick = SysTick_Cnt;   // 需要一个全局毫秒计数器，如SysTick
										// 检查是否已保持足够长时间
										else if (SysTick_Cnt - stable_start_tick >= stable_duration)
										{
												pressure_stable = 1;               // 压力稳定！
											  stable_timeout_tick=0;
												motor1_req_steps = 0;              // 清零残留请求
												motor2_req_steps = 0;
												motor3_req_steps = 0;
												// 无需立即停止电机，主循环会在处理完最后一步后自动停下
										}
								}
								else
								{
										// 一旦有一个超差，重置计时
										stable_start_tick = 0;
								}

							
								
								// 若未稳定，则正常写入移动请求
								if (!pressure_stable)
								{
									  if((real_Pressure_sensor_1>20)&&(real_Pressure_sensor_2>20)&&(real_Pressure_sensor_3>20))
										{
												// 首次进入超时范围，记录时刻
												if (stable_timeout_tick == 0)
														stable_timeout_tick = SysTick_Cnt;   // 需要一个全局毫秒计数器，如SysTick
												// 检查是否已保持足够长时间
												else if (SysTick_Cnt - stable_timeout_tick >= stable_timeout)
												{
														stable_timeout_tick=0;
														pressure_stable = 1;               // 压力稳定超时
														motor1_req_steps = 0;              // 清零残留请求
														motor2_req_steps = 0;
														motor3_req_steps = 0;

												}										
										}
										
									
										motor1_req_steps = adj1;
										motor2_req_steps = adj2;
										motor3_req_steps = adj3;

								}						
									
				
    }
}

void PID_Init_All(void)
{
    pid_m1.Kp = 2.0; pid_m1.Ki = 0.01; pid_m1.Kd = 0.5;
    pid_m1.integral = 0; pid_m1.prev_error = 0;
    pid_m1.output_limit = 25;   // 根据机械特性调整

    pid_m2 = pid_m1;
    pid_m3 = pid_m1;
}
void PID_Set_Point(float setpoint)
{
    pid_m1.setpoint = setpoint;
    pid_m2.setpoint = setpoint;
    pid_m3.setpoint = setpoint;
}
int PID_Compute(PID_Controller *pid, float current)
{
    float error = pid->setpoint - current;
    pid->integral += error;
    float derivative = error - pid->prev_error;
    pid->prev_error = error;

    float output = pid->Kp * error + pid->Ki * pid->integral + pid->Kd * derivative;

    // 输出限幅
    if (output > pid->output_limit) output = pid->output_limit;
    if (output < -pid->output_limit) output = -pid->output_limit;

    return (int)output;
}


// 启动电机1相对移动 steps （正=正向，负=反向），立即返回
void motor_1_StartMove(int steps)
{
    if (steps == 0) return;
    u32 temp1=0;
    temp1=abs(steps);
    // 设定方向
    if (steps > 0) 
		{
        Motor1_Forward();			  
			  move.motor_1_now = move.motor_1_now + temp1;
    } 
		else 
	  {
        Motor1_Reverse();
			  move.motor_1_now = move.motor_1_now - temp1;
    }

    move.motor_1_ok = 0;
    move.motor_1_pwm_step = 0;
    move.motor_1_total = (u32)temp1;   
		
    PWM_Init_motor_1(Motor_Pid_Speed, 71);
    motor_1_Enable();

}
void motor_2_StartMove(int steps)
{
    if (steps == 0) return;
    u32 temp2=0;
    temp2=abs(steps);
	
    // 设定方向
    if (steps > 0) {
        Motor2_Forward();
			  move.motor_2_now = move.motor_2_now + temp2;
    } else {
        Motor2_Reverse();
			  move.motor_2_now = move.motor_2_now - temp2;
    }

    move.motor_2_ok = 0;
    move.motor_2_pwm_step = 0;
    move.motor_2_total = (u32)temp2;

    PWM_Init_motor_2(Motor_Pid_Speed, 71);
    motor_2_Enable();

}
void motor_3_StartMove(int steps)
{
    if (steps == 0) return;
    u32 temp3=0;
    temp3=abs(steps);
	
    // 设定方向
    if (steps > 0) {
        Motor3_Forward();
			  move.motor_3_now = move.motor_3_now + temp3;
    } else {
        Motor3_Reverse();
			  move.motor_3_now = move.motor_3_now - temp3;
    }

    move.motor_3_ok = 0;
    move.motor_3_pwm_step = 0;
    move.motor_3_total = (u32)temp3;

    PWM_Init_motor_3(Motor_Pid_Speed, 71);
    motor_3_Enable();

}

void Process_Motor_Requests(void)
{
    // 电机1：空闲且有待移动请求
    if (motor1_req_steps != 0 && move.motor_1_ok) 
		{
        int steps1 = motor1_req_steps;
        motor1_req_steps = 0;      // 清空请求
        motor_1_StartMove(steps1);
    }

    // 电机2
    if (motor2_req_steps != 0 && move.motor_2_ok) {
        int steps2 = motor2_req_steps;
        motor2_req_steps = 0;
        motor_2_StartMove(steps2);
    }

    // 电机3
    if (motor3_req_steps != 0 && move.motor_3_ok) {
        int steps3 = motor3_req_steps;
        motor3_req_steps = 0;
        motor_3_StartMove(steps3);
    }
}

