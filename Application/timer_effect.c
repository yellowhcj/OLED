#include "timer_effect.h"
#include "page_stack.h"
#include "pages.h"
#include "home_page.h"

// 添加全局变量
uint32_t lastActivityTime = 0;

// 定时器中断回调函数
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    static uint32_t refreshCounter = 0;
    static uint32_t timeoutCounter = 0;
    uint32_t currentTime = HAL_GetTick();
    
    if (htim->Instance == TIM2) {
        // 每10ms中断一次
        refreshCounter++;
        timeoutCounter++;
        
        // 主页刷新：每100ms（10次中断）
        if (refreshCounter >= 10) {
            refreshCounter = 0;
            
            PageInfo currentPage = Stack_Top();
            if (strcmp(currentPage.pageName, "Home") == 0) {
                // 只在主页时刷新显示
                Home_OnEnter();
            }
        }
        
        // 无操作超时检查：每100ms检查一次
        if (timeoutCounter >= 10) {
            timeoutCounter = 0;
            
            PageInfo currentPage = Stack_Top();
            // 如果不是主页且30秒无操作
            if (strcmp(currentPage.pageName, "Home") != 0 && 
                currentTime - lastActivityTime >= 30000) {
                // 返回主页
                while (Stack_Size() > 1) {
                    Stack_Pop();
                }
                NavigateToPage(homePage);
            }
        }
    }
}