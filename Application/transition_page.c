#include "transition_page.h"
#include "oled.h"
#include "page_stack.h"
#include "menu_page.h"
#include "timer_effect.h"

static char transitionMessage[32] = "Enter Settings";
static uint8_t currentSelection = 0; // 0: OK选中, 1: Cancel选中

void SetTransitionMessage(const char* message)
{
    strncpy(transitionMessage, message, sizeof(transitionMessage) - 1);
    transitionMessage[sizeof(transitionMessage) - 1] = '\0';
}

// 绘制过渡页面
void DrawTransitionPage(void)
{
    OLED_Clear();
    
    // 顶部标题
    OLED_ShowString(40, 0, "Confirm", 16);
    
    // 中间提示文字
    uint8_t msgX = (128 - strlen(transitionMessage) * 6) / 2;
    OLED_ShowString(msgX, 2, transitionMessage, 16);
    
    // 绘制按钮
    if (currentSelection == 0) {
        // OK选中状态
        if (Blink_GetState(&confirmBlink)) {
            DrawInvertedText(10, 6, "OK", 12);     // 反色显示
        } else {
            OLED_ShowString(10, 6, "OK", 12);      // 正常显示
        }
        OLED_ShowString(100, 6, "Cancel", 12);     // 正常显示
    } else {
        // Cancel选中状态
        OLED_ShowString(10, 6, "OK", 12);          // 正常显示
        if (Blink_GetState(&confirmBlink)) {
            DrawInvertedText(100, 6, "Cancel", 12); // 反色显示
        } else {
            OLED_ShowString(100, 6, "Cancel", 12); // 正常显示
        }
    }
}

void Transition_OnEnter(void)
{
    currentSelection = 0; // 默认选中OK
    Blink_Enable(&confirmBlink, 1); // 启用闪烁效果
    DrawTransitionPage();
}

void Transition_SET_Handler(void)
{
    if (currentSelection == 0) {
        // OK被选中，进入菜单
        NavigateToPage(menuPage);
    } else {
        // Cancel被选中，返回上一页
        GoBack();
    }
}

void Transition_RIGHT_Handler(void)
{
    // 切换到Cancel选择
    currentSelection = 1;
    DrawTransitionPage();
}

void Transition_DOWN_Handler(void)
{
    // 切换回OK选择
    currentSelection = 0;
    DrawTransitionPage();
}

void Transition_OnExit(void)
{
    // 禁用闪烁效果
    Blink_Enable(&confirmBlink, 0);
    strcpy(transitionMessage, "Enter Settings");
    currentSelection = 0;
}

// 外部调用此函数来更新页面显示（在定时器中断或其他地方）
void Transition_RefreshDisplay(void)
{
    if (strcmp(Stack_Top().pageName, "Transition") == 0) {
        DrawTransitionPage();
    }
}

PageInfo transitionPage = {
    .setHandler = Transition_SET_Handler,
    .rightHandler = Transition_RIGHT_Handler,
    .downHandler = Transition_DOWN_Handler,
    .pageName = "Transition",
    .onEnter = Transition_OnEnter,
    .onExit = Transition_OnExit
};