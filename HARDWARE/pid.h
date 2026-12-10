#ifndef __PID_H
#define __PID_H
#include "include.h"


// PID控制器
typedef struct {
    float Kp, Ki, Kd;
    u8 setpoint;       // 目标压力值
    float integral;
    float prev_error;
    int   output_limit;   // 单次输出限幅（脉冲数）
} PID_Controller;

extern PID_Controller pid_m1, pid_m2, pid_m3;

// 移动请求（主循环处理）
extern volatile int motor1_req_steps ;
extern volatile int motor2_req_steps ;
extern volatile int motor3_req_steps ;

extern u8 enable_PID_Control;


// PID稳定控制相关
extern u8  pressure_stable;      // 压力稳定标志（1=已稳定）
extern u32 stable_start_tick;    // 进入稳定窗口的起始时刻（ms）
extern u32 stable_duration;    // 需要在目标范围内保持500ms才算稳定

// 目标压力允许误差范围（绝对值，单位与传感器一致）
extern float pressure_tolerance;

void PID_Init_All(void);
void PID_Set_Point(float setpoint);
int PID_Compute(PID_Controller *pid, float current);
void Process_Motor_Requests(void);
void TIM3_PID_Init(u16 arr, u16 psc);
#endif