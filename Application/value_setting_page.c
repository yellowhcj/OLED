#include "value_setting_page.h"
#include "oled.h"
#include "page_stack.h"
#include "data_manager.h"
#include "transition_page.h"
#include "operation_types.h"

typedef struct {
    DataType dataType;
    uint8_t editingDigits[4];
    uint8_t currentSelection;
} ValueSettingData;

static ValueSettingData valueSettingData;

void ValueSetting_OnEnter(void)
{
    // 复制当前数字到编辑缓冲区
    for (int i = 0; i < 4; i++) {
        valueSettingData.editingDigits[i] = g_Digits[valueSettingData.dataType][i];
    }
    
    valueSettingData.currentSelection = 0;
    OLED_Clear();
    DrawValueSettingPage();
    OLED_Update();
}

void DrawValueSettingPage(void)
{
    OLED_Clear();
    
    // 显示标题
    const char* titles[] = {"高位报警", "低位报警", "标定上限", "标定下限", "主显示值"};
    OLED_ShowString(0, 0, titles[valueSettingData.dataType], OLED_8X16);
    
    // 显示数值，带选中标记
    uint8_t xPos = 5;
    char displayStr[5];
    
    for (int i = 0; i < 4 - g_DecimalPoint; i++) {
        OLED_ShowChar(xPos, 20, '0' + valueSettingData.editingDigits[i], OLED_8X16);
        if(valueSettingData.currentSelection == i) OLED_ReverseArea(xPos, 20, 8, 16);
        xPos += 8;
    }
    
    // 显示小数点和单位
    if (g_DecimalPoint > 0) {
        OLED_ShowString(xPos, 20, ".", OLED_8X16);
        xPos += 8;
        
        for (int i = 4 - g_DecimalPoint; i < 4; i++) {
            OLED_ShowChar(xPos, 20, '0' + valueSettingData.editingDigits[i], OLED_8X16);
            if(valueSettingData.currentSelection == i) OLED_ReverseArea(xPos, 20, 8, 16);
            xPos += 8;
        }
    }
    
    OLED_ShowString(xPos, 20, "Pa", OLED_8X16);
    
    // 显示底部按钮
    if (valueSettingData.currentSelection == 4) {
        OLED_ShowString(10, 50, ">确定<", OLED_8X16);
        OLED_ShowString(70, 50, "取消", OLED_8X16);
    } else if (valueSettingData.currentSelection == 5) {
        OLED_ShowString(10, 50, "确定", OLED_8X16);
        OLED_ShowString(70, 50, ">取消<", OLED_8X16);
    } else {
        OLED_ShowString(10, 50, "确定", OLED_8X16);
        OLED_ShowString(70, 50, "取消", OLED_8X16);
    }
    
    OLED_Update();
}

void ValueSetting_SET_Handler(void)
{
    if (valueSettingData.currentSelection < 4) {
        // 数字位+1
        valueSettingData.editingDigits[valueSettingData.currentSelection] = (valueSettingData.editingDigits[valueSettingData.currentSelection] + 1) % 10;
        DrawValueSettingPage();
    } else if (valueSettingData.currentSelection == 4) {
        // 确定按钮 - 准备数据并跳转到确认页面
        OperationData data;
        data.valueData.dataType = valueSettingData.dataType;
        for (int i = 0; i < 4; i++) {
            data.valueData.digits[i] = valueSettingData.editingDigits[i];
        }
        
        SetTransitionOperation(OP_SAVE_VALUE, data);
        SetTransitionMessage("保存更改？");
        NavigateToPage(transitionPage);
    } else {
        // 取消按钮
        GoBack();
    }
}

void ValueSetting_RIGHT_Handler(void)
{
    valueSettingData.currentSelection = (valueSettingData.currentSelection + 1) % 6;
    DrawValueSettingPage();
}

void ValueSetting_DOWN_Handler(void)
{
    valueSettingData.currentSelection = (valueSettingData.currentSelection + 5) % 6;
    DrawValueSettingPage();
}

void ValueSetting_SetDataType(DataType type)
{
    valueSettingData.dataType = type;
}

PageInfo valueSettingPage = {
    .setHandler = ValueSetting_SET_Handler,
    .rightHandler = ValueSetting_RIGHT_Handler,
    .downHandler = ValueSetting_DOWN_Handler,
    .pageName = "ValueSetting",
    .onEnter = ValueSetting_OnEnter,
    .onExit = NULL
};