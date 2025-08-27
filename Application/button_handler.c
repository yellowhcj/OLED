#include "button_handler.h"
#include "page_stack.h"
#include "timer_effect.h"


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
    static uint32_t lastReleaseTime[3] = {0, 0, 0}; // 每个按钮的最后释放时间
    static uint8_t buttonStates[3] = {1, 1, 1}; // 默认释放状态（上拉）
    uint32_t currentTime = HAL_GetTick();
    
    // 只更新活动时间，不重置其他计数器
    lastActivityTime = currentTime;
    
    // 读取当前按钮实际状态
    uint8_t currentState;
    uint8_t buttonIndex = 0;
    
    switch (GPIO_Pin) {
        case GPIO_PIN_12:
            currentState = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12);
            buttonIndex = 0;
            break;
        case GPIO_PIN_15:
            currentState = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15);
            buttonIndex = 1;
            break;
        case GPIO_PIN_10:
            currentState = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_10);
            buttonIndex = 2;
            break;
        default:
            __HAL_GPIO_EXTI_CLEAR_IT(GPIO_Pin);
            return;
    }
    
    // 检查状态变化
    if (currentState == buttonStates[buttonIndex]) {
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_Pin);
        return; // 状态没有变化，可能是误触发
    }
    
    // 防抖动处理
    if (currentTime - lastButtonTime < 20) {
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_Pin);
        return;
    }
    
    // 检查是否是上升沿（释放）后短时间内又出现下降沿（按下）
    if (currentState == 0 && // 当前是按下状态（下降沿）
        buttonStates[buttonIndex] == 1 && // 之前是释放状态
        currentTime - lastReleaseTime[buttonIndex] < 200) { // 释放后200ms内
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_Pin);
        return; // 忽略这次按下
    }
    
    lastButtonTime = currentTime;
    buttonStates[buttonIndex] = currentState;
    
    // 如果是上升沿（释放），记录释放时间
    if (currentState == 1) {
        lastReleaseTime[buttonIndex] = currentTime;
    }
    
    // 只处理下降沿（按下事件）
    if (currentState == 0) { // 按下状态
        // 获取当前页面
        PageInfo currentPage = Stack_Top();
        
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
    
    __HAL_GPIO_EXTI_CLEAR_IT(GPIO_Pin);
}