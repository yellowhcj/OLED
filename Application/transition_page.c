#include "transition_page.h"
#include "oled.h"
#include "page_stack.h"
#include "menu_page.h"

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
    
    // 顶部标题 - 居中
    //OLED_ShowString(40, 0, "Confirm", 16);
    
    // 中间提示文字 - 居中
    uint8_t msgX = (128 - strlen(transitionMessage) * 6) / 2;
    if (msgX > 128) msgX = 0;
    OLED_ShowString(msgX, 15, transitionMessage, OLED_8X16);
    
    // 底部按钮布局 - 确保在屏幕内
    OLED_ShowString(10, 48, "确定", OLED_8X16);        // 左下
    OLED_ShowString(90, 48, "取消", OLED_8X16);   // 右下
    
    // 根据选择状态绘制反色
    if (currentSelection == 0) {
        OLED_ShowString(10, 48, "确定<", OLED_8X16);
    } else {
        OLED_ShowString(90, 48, "取消<", OLED_8X16);
    }
    OLED_Update();
}


void Transition_OnEnter(void)
{
    currentSelection = 0;
    DrawTransitionPage();
}

void Transition_SET_Handler(void)
{
    if (currentSelection == 0) {
        NavigateToPage(menuPage);
    } else {
        GoBack();
    }
}

void Transition_RIGHT_Handler(void)
{
    currentSelection = 1 - currentSelection;
    DrawTransitionPage();
}

void Transition_DOWN_Handler(void)
{
    currentSelection = 1 - currentSelection;
    DrawTransitionPage();
}

void Transition_OnExit(void)
{
    strcpy(transitionMessage, "Enter Settings");
    currentSelection = 0;
}


PageInfo transitionPage = {
    .setHandler = Transition_SET_Handler,
    .rightHandler = Transition_RIGHT_Handler,
    .downHandler = Transition_DOWN_Handler,
    .pageName = "Transition",
    .onEnter = Transition_OnEnter,
    .onExit = Transition_OnExit
};