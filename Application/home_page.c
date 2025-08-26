#include "home_page.h"
#include "oled.h"
#include "page_stack.h"
#include "transition_page.h"

void Home_SET_Handler(void)
{
    // 只有SET按钮有效，进入过渡页面
    SetTransitionMessage("进入设置菜单？");
    NavigateToPage(transitionPage);
}

void Home_RIGHT_Handler(void)
{
    // 直接忽略，不显示提示
}

void Home_DOWN_Handler(void)
{
    // 直接忽略，不显示提示
}

void Home_OnEnter(void)
{
    OLED_Clear();
    OLED_ShowString(30, 2, "WELCOME", OLED_8X16);
    OLED_ShowString(20, 4, "Press SET", OLED_8X16);
    // 添加更明确的提示
    OLED_ShowString(10, 6, "SET:Enter Menu", OLED_8X16);
    OLED_Update();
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