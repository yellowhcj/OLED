#include "menu_page.h"
#include "oled.h"
#include "page_stack.h"
#include "home_page.h"
#include "value_setting_page.h"  // 添加这行
#include "decimal_setting_page.h" // 添加这行
#include "data_manager.h"         // 添加这行
#include "pages.h"
#include "operation_types.h"

#define MENU_ITEMS_COUNT 7

static const char* menuItems[MENU_ITEMS_COUNT] = {
    "高位报警",
    "低位报警", 
    "小数点位",
    "标定上限",
    "标定下限",
    "恢复出厂设置",
    "返回主页"
};

static int currentSelection = 0;

void DisplayMenu(void)
{
    OLED_Clear();
    OLED_ShowString(10, 0, "设置菜单", OLED_8X16);
    
    if(currentSelection){
        // 显示当前选项和前后的选项，使用箭头标记
        for (int i = -1; i <= 1; i++) {
            int index = currentSelection + i;
            if (index >= 0 && index < MENU_ITEMS_COUNT) {
                uint8_t yPos = 20 + (i + 1) * 20;
                
                if (i == 0) {
                    // 当前选中的项目 - 显示箭头
                    OLED_ShowString(10, yPos, ">", OLED_8X16);
                    OLED_ShowString(20, yPos, menuItems[index], OLED_8X16);
                } else {
                    // 其他项目 - 正常显示
                    OLED_ShowString(20, yPos, menuItems[index], OLED_8X16);
                }
            }
        }
    }
    else{
        for (int i = 0; i < 3; i++) {
            int index = currentSelection + i;
            if (index >= 0 && index < MENU_ITEMS_COUNT) {
                uint8_t yPos = 20 + i * 20;  // 每项间隔20像素
                
                if (i == 0) {
                    // 当前选中的项目 - 显示箭头
                    OLED_ShowString(10, yPos, ">", OLED_8X16);
                    OLED_ShowString(20, yPos, menuItems[index], OLED_8X16);
                } else {
                    // 其他项目 - 正常显示
                    OLED_ShowString(20, yPos, menuItems[index], OLED_8X16);
                }
            }
        }
    }
    OLED_Update();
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
        // 根据选择进入不同的设置页面
        switch (currentSelection) {
            case 0: // 高位报警
                ValueSetting_SetDataType(DATA_HIGH_ALARM);
                NavigateToPage(valueSettingPage);
                break;
            case 1: // 低位报警
                ValueSetting_SetDataType(DATA_LOW_ALARM);
                NavigateToPage(valueSettingPage);
                break;
            case 2: // 小数点位
                NavigateToPage(decimalSettingPage);
                break;
            case 3: // 标定上限
                ValueSetting_SetDataType(DATA_CALIB_HIGH);
                NavigateToPage(valueSettingPage);
                break;
            case 4: // 标定下限
                ValueSetting_SetDataType(DATA_CALIB_LOW);
                NavigateToPage(valueSettingPage);
                break;
            case 5: // 恢复出厂设置
                SetTransitionOperation(OP_FACTORY_RESET, (OperationData){0});
                SetTransitionMessage("恢复出厂设置???");
                NavigateToPage(transitionPage);
                break;
        }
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
    DisplayMenu();
}

void Menu_OnExit(void)
{
    currentSelection = 0;
}

PageInfo menuPage = {
    .setHandler = Menu_SET_Handler,
    .rightHandler = Menu_RIGHT_Handler,
    .downHandler = Menu_DOWN_Handler,
    .pageName = "Menu",
    .onEnter = Menu_OnEnter,
    .onExit = Menu_OnExit
    // 移除onTimer和blinkEffect
};