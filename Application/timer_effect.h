#ifndef __TIMER_EFFECT_H
#define __TIMER_EFFECT_H

#include "stm32f1xx_hal.h"

// 闪烁效果结构
typedef struct {
    uint8_t isInverted;
    uint8_t enabled;
} BlinkEffect;

// 初始化函数
void TimerEffect_Init(void);
void Blink_Enable(BlinkEffect* effect, uint8_t enable);
uint8_t Blink_GetState(BlinkEffect* effect);

// 全局闪烁效果
extern BlinkEffect confirmBlink;
extern BlinkEffect menuBlink;

#endif