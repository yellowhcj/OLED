#include "menu_page.h"
#include "oled.h"
#include "page_stack.h"
#include "home_page.h"
#include "timer_effect.h"

#define MENU_ITEMS_COUNT 5

static const char* menuItems[MENU_ITEMS_COUNT] = {
    "Item 1",
    "Item 2", 
    "Item 3",
    "Item 4",
    "Back to Home"
};

static int currentSelection = 0;

void DisplayMenu(void)
{
    OLED_Clear();
    OLED_ShowString(40, 0, "MENU", 16);
    
    // 显示当前选项和前后的选项
    for (int i = -1; i <= 1; i++) {
        int index = currentSelection + i;
        if (index >= 0 && index < MENU_ITEMS_COUNT) {
            uint8_t yPos = 2 + (i + 1) * 2;
            if (i == 0) {
                // 当前选中的项目
                if (Blink_GetState(&menuBlink)) {
                    DrawInvertedText(20, yPos, menuItems[index], 16);
                } else {
                    OLED_ShowString(20, yPos, ">", 16);
                    OLED_ShowString(30, yPos, menuItems[index], 16);
                }
            } else {
                // 其他项目
                OLED_ShowString(30, yPos, menuItems[index], 16);
            }
        }
    }
}

void Menu_SET_Handler(void)
{
    if (currentSelection == MENU_ITEMS_COUNT - 1) {
        // 返回主页
        while (Stack_Size() > 1) {
            Stack_Pop();
        }
        NavigateToPage(homePage);
    } else {
        // 其他选项的处理
        OLED_Clear();
        OLED_ShowString(0, 0, "Selected:", 16);
        OLED_ShowString(0, 2, menuItems[currentSelection], 16);
        HAL_Delay(800);
        DisplayMenu();
    }
}

void Menu_RIGHT_Handler(void)
{
    currentSelection++;
    if (currentSelection >= MENU_ITEMS_COUNT) {
        currentSelection = 0;
    }
    DisplayMenu();
}

void Menu_DOWN_Handler(void)
{
    currentSelection--;
    if (currentSelection < 0) {
        currentSelection = MENU_ITEMS_COUNT - 1;
    }
    DisplayMenu();
}

void Menu_OnEnter(void)
{
    currentSelection = 0;
    Blink_Enable(&menuBlink, 1);
    DisplayMenu();
}

void Menu_OnExit(void)
{
    currentSelection = 0;
    Blink_Enable(&menuBlink, 0);
}

// 外部刷新函数
void Menu_RefreshDisplay(void)
{
    if (strcmp(Stack_Top().pageName, "Menu") == 0) {
        DisplayMenu();
    }
}

PageInfo menuPage = {
    .setHandler = Menu_SET_Handler,
    .rightHandler = Menu_RIGHT_Handler,
    .downHandler = Menu_DOWN_Handler,
    .pageName = "Menu",
    .onEnter = Menu_OnEnter,
    .onExit = Menu_OnExit
};