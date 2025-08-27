#ifndef __DATA_MANAGER_H
#define __DATA_MANAGER_H

#include <stdint.h>
#include "stm32f1xx_hal.h"

// 数值类型定义
typedef enum {
    DATA_HIGH_ALARM = 0,  // 高位报警
    DATA_LOW_ALARM,       // 低位报警  
    DATA_CALIB_HIGH,      // 标定上限
    DATA_CALIB_LOW,       // 标定下限
    DATA_MAIN_DISPLAY,    // 主显示值
    DATA_TYPE_COUNT       // 数据类型数量
} DataType;

// 全局数据数组（只存储4个数字）
extern uint8_t g_Digits[DATA_TYPE_COUNT][4];  // 每个值4个数字(0-9)
extern uint8_t g_DecimalPoint;  // 小数位数 (0-3)



// 初始化函数
void DataManager_Init(void);
// 保存数据到Flash
void DataManager_Save(void);
// 恢复出厂设置
void DataManager_FactoryReset(void);
// 从Flash加载数据
void DataManager_Load(void);
// 格式化显示数值
void DataManager_GetDisplayString(DataType type, char* buffer, uint8_t bufferSize);

#endif