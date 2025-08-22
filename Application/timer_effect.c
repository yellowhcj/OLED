#include "timer_effect.h"
#include "transition_page.h"
#include "menu_page.h"

// 全局闪烁效果
BlinkEffect confirmBlink = {0};
BlinkEffect menuBlink = {0};

// 定时器句柄
extern TIM_HandleTypeDef htim2;

void TimerEffect_Init(void)
{
    // 启动定时器，10ms中断一次
    HAL_TIM_Base_Start_IT(&htim2);
}

void Blink_Enable(BlinkEffect* effect, uint8_t enable)
{
    effect->enabled = enable;
    effect->isInverted = 0;
}

uint8_t Blink_GetState(BlinkEffect* effect)
{
    if (effect->enabled) {
        return effect->isInverted;
    }
    return 0;
}

// 定时器中断回调函数
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    //OLED_ShowString(0, 6, "GdBye", 16);
    static uint32_t blinkCounter = 0;
    
    if (htim->Instance == TIM2) {
        blinkCounter++;
        
        // 每50个中断（500ms）切换一次闪烁状态
        if (blinkCounter >= 50) {
            blinkCounter = 0;
            
            uint8_t needRefresh = 0;
            
            // 更新过渡页面的闪烁
            if (confirmBlink.enabled) {
                confirmBlink.isInverted = !confirmBlink.isInverted;
                needRefresh = 1;
            }
            
            // 更新菜单页面的闪烁
            if (menuBlink.enabled) {
                menuBlink.isInverted = !menuBlink.isInverted;
                needRefresh = 1;
            }
            
            // 如果需要刷新，更新显示
            if (needRefresh) {
                // 检查当前页面并刷新
                PageInfo currentPage = Stack_Top();
                if (strcmp(currentPage.pageName, "Transition") == 0) {
                    DrawTransitionPage();
                } else if (strcmp(currentPage.pageName, "Menu") == 0) {
                    DisplayMenu();
                }
            }
        }
    }
}