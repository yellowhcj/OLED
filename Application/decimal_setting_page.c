#include "decimal_setting_page.h"
#include "oled.h"
#include "page_stack.h"
#include "data_manager.h"
#include "transition_page.h"
#include "operation_types.h"

static uint8_t currentSelection = 0; // 0:数字位, 1:确定, 2:取消
static uint8_t editingDecimal = 1;

void DecimalSetting_OnEnter(void)
{
    editingDecimal = g_DecimalPoint;
    currentSelection = 0;
    
    DrawDecimalSettingPage();
}

void DrawDecimalSettingPage(void)
{
    OLED_Clear();
    
    // 显示标题
    OLED_ShowString(0, 0, "小数点位", OLED_8X16);

    char Buffer[4] = {'>', (char)(editingDecimal + '0'), '<', '\0'};
    
    if(currentSelection){
        Buffer[0] = Buffer[2] = ' ';
    }
    OLED_ShowString(50, 20, Buffer, OLED_8X16);
    
    // 显示底部按钮
    if (currentSelection == 1) {
        OLED_ShowString(10, 50, ">确定<", OLED_8X16);
        OLED_ShowString(70, 50, "取消", OLED_8X16);
    } else if (currentSelection == 2) {
        OLED_ShowString(10, 50, "确定", OLED_8X16);
        OLED_ShowString(70, 50, ">取消<", OLED_8X16);
    } else {
        OLED_ShowString(10, 50, "确定", OLED_8X16);
        OLED_ShowString(70, 50, "取消", OLED_8X16);
    }
    OLED_Update();
}

void DecimalSetting_SET_Handler(void)
{
    if (currentSelection == 0) {
        // 小数点位+1
        editingDecimal = (editingDecimal + 1) % 4;
        DrawDecimalSettingPage();
    } else if (currentSelection == 1) {
        // 确定按钮 - 准备数据并跳转到确认页面
        OperationData data;
        data.decimalData.decimalPoint = editingDecimal;
        
        SetTransitionOperation(OP_SAVE_DECIMAL, data);
        SetTransitionMessage("保存更改？");
        NavigateToPage(transitionPage);
    } else {
        GoBack();
    }
}

void DecimalSetting_RIGHT_Handler(void)
{
    currentSelection = (currentSelection + 1) % 3;
    DrawDecimalSettingPage();
}

void DecimalSetting_DOWN_Handler(void)
{
    currentSelection = (currentSelection + 2) % 3; // 相当于-1
    DrawDecimalSettingPage();
}

PageInfo decimalSettingPage = {
    .setHandler = DecimalSetting_SET_Handler,
    .rightHandler = DecimalSetting_RIGHT_Handler,
    .downHandler = DecimalSetting_DOWN_Handler,
    .pageName = "DecimalSetting",
    .onEnter = DecimalSetting_OnEnter,
    .onExit = NULL
};