#ifndef __PULSE_TASK_H
#define __PULSE_TASK_H
#include "include.h"



void usb_send_pre_data(u8 Cmd,u8 cun,u8 guan,u8 chi);	
void usb_send_version(void);//远程升级发送当前版本
#endif

