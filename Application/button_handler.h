#ifndef __BUTTON_HANDLER_H
#define __BUTTON_HANDLER_H

#include "stm32f1xx_hal.h"
#include "oled.h"

// 按钮类型枚举
typedef enum {
    BUTTON_SET = 0,
    BUTTON_RIGHT,
    BUTTON_DOWN,
    BUTTON_COUNT
} ButtonType;

// 按钮处理函数类型
typedef void (*ButtonHandlerFunc)(void);

// 按钮处理结构体
typedef struct {
    ButtonHandlerFunc setHandler;
    ButtonHandlerFunc rightHandler;
    ButtonHandlerFunc downHandler;
} ButtonHandlers;

// 全局按钮处理结构体
extern ButtonHandlers currentButtonHandlers;

// 函数声明
void Button_InitHandlers(void);
void Button_SetHandlers(ButtonHandlers newHandlers);
void Button_EXTI_Handler(uint16_t GPIO_Pin);

// 默认处理函数
void Default_SET_Handler(void);
void Default_RIGHT_Handler(void);
void Default_DOWN_Handler(void);

#endif /* __BUTTON_HANDLER_H */