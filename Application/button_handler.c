#include "button_handler.h"
#include "page_stack.h"

// 初始化处理函数
void Button_InitHandlers(void)
{
    Stack_Init();
    Stack_Push(defaultPage); // 压入默认页面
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
    
    // 获取当前页面
    PageInfo currentPage = Stack_Top();
    
    // 根据引脚调用对应的处理函数
    switch (GPIO_Pin) {
        case GPIO_PIN_12:
            if (currentPage.setHandler != NULL) {
                currentPage.setHandler();
            }
            break;
            
        case GPIO_PIN_15:
            if (currentPage.rightHandler != NULL) {
                currentPage.rightHandler();
            }
            break;
            
        case GPIO_PIN_10:
            if (currentPage.downHandler != NULL) {
                currentPage.downHandler();
            }
            break;
    }
}
