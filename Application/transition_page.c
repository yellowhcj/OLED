#include "transition_page.h"
#include "oled.h"
#include "page_stack.h"
#include "menu_page.h"

static char transitionMessage[32] = "Enter Settings";

void SetTransitionMessage(const char* message)
{
    strncpy(transitionMessage, message, sizeof(transitionMessage) - 1);
    transitionMessage[sizeof(transitionMessage) - 1] = '\0';
}

void Transition_SET_Handler(void)
{
    // SET进入菜单页面
    NavigateToPage(menuPage);
}

void Transition_RIGHT_Handler(void)
{
    // RIGHT按钮确认
    OLED_Clear();
    OLED_ShowString(0, 0, "Confirmed!", 16);
    HAL_Delay(500);
    GoBack(); // 返回上一页
}

void Transition_DOWN_Handler(void)
{
    // DOWN按钮取消
    OLED_Clear();
    OLED_ShowString(0, 0, "Cancelled!", 16);
    HAL_Delay(500);
    GoBack(); // 返回上一页
}

void Transition_OnEnter(void)
{
    OLED_Clear();
    OLED_ShowString(0, 0, "Confirm?", 16);
    OLED_ShowString(0, 2, transitionMessage, 16);
    OLED_ShowString(0, 4, "SET:OK RIGHT:Yes", 12);
    OLED_ShowString(0, 6, "DOWN:Cancel", 12);
}

void Transition_OnExit(void)
{
    // 过渡页面退出时重置消息
    strcpy(transitionMessage, "Enter Settings");
}

PageInfo transitionPage = {
    .setHandler = Transition_SET_Handler,
    .rightHandler = Transition_RIGHT_Handler,
    .downHandler = Transition_DOWN_Handler,
    .pageName = "Transition",
    .onEnter = Transition_OnEnter,
    .onExit = Transition_OnExit
};