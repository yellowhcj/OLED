#include "button_handler.h"
#include <string.h>

// 全局按钮处理结构体
ButtonHandlers currentButtonHandlers;

// 默认处理函数
void Default_SET_Handler(void)
{
    OLED_Clear();
    OLED_ShowString(0, 0, "SET Button", 16);
    OLED_ShowString(0, 2, "Pressed!", 16);
    OLED_ShowString(0, 4, "Default Handler", 16);
}

void Default_RIGHT_Handler(void)
{
    OLED_Clear();
    OLED_ShowString(64, 0, "RIGHT", 16);
    OLED_ShowString(64, 2, "Button", 16);
    OLED_ShowString(64, 4, "Pressed!", 16);
}

void Default_DOWN_Handler(void)
{
    OLED_Clear();
    OLED_ShowString(0, 4, "DOWN Button", 16);
    OLED_ShowString(0, 6, "Pressed!", 16);
}

// 初始化默认处理函数
void Button_InitHandlers(void)
{
    currentButtonHandlers.setHandler = Default_SET_Handler;
    currentButtonHandlers.rightHandler = Default_RIGHT_Handler;
    currentButtonHandlers.downHandler = Default_DOWN_Handler;
}

// 设置新的处理函数
void Button_SetHandlers(ButtonHandlers newHandlers)
{
    // 只更新非空的处理函数
    if (newHandlers.setHandler != NULL) {
        currentButtonHandlers.setHandler = newHandlers.setHandler;
    }
    if (newHandlers.rightHandler != NULL) {
        currentButtonHandlers.rightHandler = newHandlers.rightHandler;
    }
    if (newHandlers.downHandler != NULL) {
        currentButtonHandlers.downHandler = newHandlers.downHandler;
    }
}

// 中断处理函数
void Button_EXTI_Handler(uint16_t GPIO_Pin)
{
    static uint32_t lastButtonTime = 0;
    uint32_t currentTime = HAL_GetTick();
    
    // 防抖动处理
    if (currentTime - lastButtonTime < 20) {
        return;
    }
    lastButtonTime = currentTime;
    
    // 清除中断标志
    __HAL_GPIO_EXTI_CLEAR_IT(GPIO_Pin);
    
    // 根据引脚调用对应的处理函数
    switch (GPIO_Pin) {
        case GPIO_PIN_12:
            if (currentButtonHandlers.setHandler != NULL) {
                currentButtonHandlers.setHandler();
            }
            break;
            
        case GPIO_PIN_15:
            if (currentButtonHandlers.rightHandler != NULL) {
                currentButtonHandlers.rightHandler();
            }
            break;
            
        case GPIO_PIN_10:
            if (currentButtonHandlers.downHandler != NULL) {
                currentButtonHandlers.downHandler();
            }
            break;
    }
}