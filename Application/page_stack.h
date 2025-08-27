#ifndef __PAGE_STACK_H
#define __PAGE_STACK_H

#include "stm32f1xx_hal.h"
#include "oled.h"

// 按钮处理函数类型
typedef void (*ButtonHandlerFunc)(void);

// 页面信息结构体（增强版）
typedef struct {
    ButtonHandlerFunc setHandler;
    ButtonHandlerFunc rightHandler;
    ButtonHandlerFunc downHandler;
    char pageName[16];
    void (*onEnter)(void);
    void (*onExit)(void);
} PageInfo;

// 栈结构体
typedef struct {
    PageInfo pages[10];         // 页面栈
    int top;                    // 栈顶指针
    int capacity;               // 栈容量
} PageStack;

// 全局页面栈
extern PageStack pageStack;

// 栈操作函数
void Stack_Init(void);
int Stack_Push(PageInfo page);
PageInfo Stack_Pop(void);
PageInfo Stack_Top(void);
PageInfo Stack_Second(void);
int Stack_IsEmpty(void);
int Stack_IsFull(void);
int Stack_Size(void);

// 页面管理函数
void NavigateToPage(PageInfo newPage);
void GoBack(void);
void RefreshCurrentPage(void);

// 默认页面
extern PageInfo defaultPage;

#endif /* __PAGE_STACK_H */
