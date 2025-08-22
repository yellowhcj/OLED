#ifndef __BUTTON_HANDLER_H
#define __BUTTON_HANDLER_H

#include "stm32f1xx_hal.h"
#include "page_stack.h"  // 包含页面栈头文件

// 函数声明
void Button_InitHandlers(void);
void Button_EXTI_Handler(uint16_t GPIO_Pin);

#endif /* __BUTTON_HANDLER_H */
