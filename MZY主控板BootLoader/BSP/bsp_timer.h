#ifndef __BSP_TIMER_H_
#define  __BSP_TIMER_H_
#include "main.h"
/*****************************************************************/
#define TIM3_CONFIG_ENABLED     (1)

#if TIM3_CONFIG_ENABLED > 0
void TIM3_Int_Init(u16 arr, u16 psc);
#endif

#endif
