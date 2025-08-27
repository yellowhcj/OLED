#ifndef __TIMER_EFFECT_H
#define __TIMER_EFFECT_H

#include "stm32f1xx_hal.h"

// 移除BlinkEffect结构体和相关函数
// 只保留定时器初始化
	extern uint32_t lastActivityTime;

void TimerEffect_Init(void);

#endif