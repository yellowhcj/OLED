#include "home_page.h"
#include "oled.h"
#include "page_stack.h"
#include "transition_page.h"

void Home_SET_Handler(void)
{
    // 只有SET按钮有效，进入过渡页面
    NavigateToPage(transitionPage);
}

void Home_RIGHT_Handler(void)
{
    // 其他按钮无效，只显示提示
    OLED_Clear();
    OLED_ShowString(0, 0, "Home Page", 16);
    OLED_ShowString(0, 2, "Press SET to", 16);
    OLED_ShowString(0, 4, "continue", 16);
    HAL_Delay(1000);
    RefreshCurrentPage();
}

void Home_DOWN_Handler(void)
{
    // 其他按钮无效，只显示提示
    OLED_Clear();
    OLED_ShowString(0, 0, "Home Page", 16);
    OLED_ShowString(0, 2, "Press SET to", 16);
    OLED_ShowString(0, 4, "continue", 16);
    HAL_Delay(1000);
    RefreshCurrentPage();
}

void Home_OnEnter(void)
{
    OLED_Clear();
    OLED_ShowString(30, 2, "WELCOME", 16);
    OLED_ShowString(20, 4, "Press SET", 16);
}

void Home_OnExit(void)
{
    // 主页退出时不特别处理
}

PageInfo homePage = {
    .setHandler = Home_SET_Handler,
    .rightHandler = Home_RIGHT_Handler,
    .downHandler = Home_DOWN_Handler,
    .pageName = "Home",
    .onEnter = Home_OnEnter,
    .onExit = Home_OnExit
};