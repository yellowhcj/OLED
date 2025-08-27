#include "home_page.h"
#include "oled.h"
#include "page_stack.h"
#include "transition_page.h"
#include "data_manager.h"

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
    
    // 获取格式化后的显示字符串
    char displayStr[20];
    DataManager_GetDisplayString(DATA_MAIN_DISPLAY, displayStr, sizeof(displayStr));
    
    // 居中显示
    uint8_t xPos = (128 - strlen(displayStr) * 8) / 2;
    OLED_ShowString(xPos, 20, displayStr, OLED_8X16);
    
    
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