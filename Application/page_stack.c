#include "page_stack.h"
#include <string.h>

// 全局页面栈
PageStack pageStack;

// 默认页面处理函数
void Default_SET_Handler(void)
{
    OLED_Clear();
    OLED_ShowString(0, 0, "SET Button", 16);
    OLED_ShowString(0, 2, "Default Handler", 16);
}

void Default_RIGHT_Handler(void)
{
    OLED_Clear();
    OLED_ShowString(64, 0, "RIGHT", 16);
    OLED_ShowString(64, 2, "Default Handler", 16);
}

void Default_DOWN_Handler(void)
{
    OLED_Clear();
    OLED_ShowString(0, 4, "DOWN Button", 16);
    OLED_ShowString(0, 6, "Default Handler", 16);
}

void Default_OnEnter(void)
{
    OLED_Clear();
    OLED_ShowString(0, 0, "Default Page", 16);
    OLED_ShowString(0, 2, "Entered", 16);
}

void Default_OnExit(void)
{
    // 默认退出时不做什么
}

// 默认页面
PageInfo defaultPage = {
    .setHandler = Default_SET_Handler,
    .rightHandler = Default_RIGHT_Handler,
    .downHandler = Default_DOWN_Handler,
    .pageName = "Default",
    .onEnter = Default_OnEnter,
    .onExit = Default_OnExit
};

// 初始化栈
void Stack_Init(void)
{
    pageStack.top = -1;
    pageStack.capacity = 10;
    memset(pageStack.pages, 0, sizeof(pageStack.pages));
}

// 压入页面
int Stack_Push(PageInfo page)
{
    if (Stack_IsFull()) {
        //调试
        //OLED_ShowString(0, 0, "Stack Full", OLED_8X16);
        //OLED_Update();
        return 0; // 栈满，压入失败
    }
    
    // 调用当前页面的退出回调（如果有）
    if (!Stack_IsEmpty() && pageStack.pages[pageStack.top].onExit != NULL) {
        pageStack.pages[pageStack.top].onExit();
    }
    
    pageStack.top++;
    pageStack.pages[pageStack.top] = page;
    
    // 调用新页面的进入回调（如果有）
    if (page.onEnter != NULL) {
        page.onEnter();
    }
    
    return 1; // 压入成功
}

// 弹出页面
PageInfo Stack_Pop(void)
{
    if (Stack_IsEmpty()) {
        return defaultPage; // 栈空，返回默认页面
    }
    
    PageInfo poppedPage = pageStack.pages[pageStack.top];
    
    // 调用弹出页面的退出回调（如果有）
    if (poppedPage.onExit != NULL) {
        poppedPage.onExit();
    }
    
    pageStack.top--;
    
    // 调用新栈顶页面的进入回调（如果有）
    // if (!Stack_IsEmpty() && pageStack.pages[pageStack.top].onEnter != NULL) {
    //     pageStack.pages[pageStack.top].onEnter();
    // }
    
    return poppedPage;
}

// 获取栈顶页面
PageInfo Stack_Top(void)
{
    if (Stack_IsEmpty()) {
        return defaultPage;
    }
    return pageStack.pages[pageStack.top];
}

// 获取栈顶第二个页面
PageInfo Stack_Second(void)
{
    if (Stack_Size() < 2) {
        return defaultPage;
    }
    return pageStack.pages[pageStack.top - 1];
}

// 检查栈是否为空
int Stack_IsEmpty(void)
{
    return pageStack.top == -1;
}

// 检查栈是否已满
int Stack_IsFull(void)
{
    return pageStack.top == pageStack.capacity - 1;
}

// 获取栈大小
int Stack_Size(void)
{
    return pageStack.top + 1;
}

// 导航到新页面
void NavigateToPage(PageInfo newPage)
{
    Stack_Push(newPage);
}

// 返回上一页面
void GoBack(void)
{
    if (Stack_Size() > 1) { // 至少有一个页面在栈中时才返回
        Stack_Pop();
    }
    Stack_Top().onEnter();
}

// 刷新当前页面
void RefreshCurrentPage(void)
{
    if (!Stack_IsEmpty() && pageStack.pages[pageStack.top].onEnter != NULL) {
        pageStack.pages[pageStack.top].onEnter();
    }
}
