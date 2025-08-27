#ifndef __VALUE_SETTING_PAGE_H
#define __VALUE_SETTING_PAGE_H

#include "page_stack.h"
#include "data_manager.h"

extern PageInfo valueSettingPage;


// 设置当前编辑的数据类型
void ValueSetting_SetDataType(DataType type);
void DrawValueSettingPage(void);
void ValueSetting_SaveCurrentData(void);

#endif