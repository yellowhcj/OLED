#include "timer_effect.h"

// 移除全局闪烁变量
// 移除Blink_Enable和Blink_GetState函数

// 定时器中断回调函数可以完全移除或者留空
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    // 留空，不处理任何闪烁逻辑
    if (htim->Instance == TIM2) {
        // 可以保留定时器运行，但不处理闪烁
    }
}