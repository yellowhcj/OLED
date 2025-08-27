#include "data_manager.h"
#include <string.h>
#include <stdio.h>

// 默认数字（每个值4个数字）
uint8_t g_Digits[DATA_TYPE_COUNT][4] = {
    {4, 5, 6, 7},  // 高位报警: 4567
    {1, 0, 0, 0},  // 低位报警: 1000
    {5, 0, 0, 0},  // 标定上限: 5000
    {0, 0, 0, 0},  // 标定下限: 0000
    {3, 4, 5, 6}   // 主显示值: 3456
};
uint8_t g_DecimalPoint = 1;

// Flash存储地址
#define FLASH_USER_START_ADDR  0x0801F000

// 数据结构体
typedef struct {
    uint8_t digits[DATA_TYPE_COUNT][4];
    uint8_t decimalPoint;
    uint8_t checksum;
} DataStore_t;

void DataManager_Init(void)
{
    DataManager_Load();
}

uint8_t CalculateChecksum(uint8_t* data, uint32_t size)
{
    uint8_t checksum = 0;
    for (uint32_t i = 0; i < size; i++) {
        checksum += data[i];
    }
    return checksum;
}

void DataManager_Save(void)
{
    DataStore_t dataStore;
    
    memcpy(dataStore.digits, g_Digits, sizeof(g_Digits));
    dataStore.decimalPoint = g_DecimalPoint;
    dataStore.checksum = CalculateChecksum((uint8_t*)&dataStore, sizeof(DataStore_t) - 1);
    
    HAL_FLASH_Unlock();
    
    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t PageError = 0;
    
    EraseInitStruct.TypeErase = FLASH_TYPEERASE_PAGES;
    EraseInitStruct.PageAddress = FLASH_USER_START_ADDR;
    EraseInitStruct.NbPages = 1;
    
    HAL_FLASHEx_Erase(&EraseInitStruct, &PageError);
    
    uint32_t Address = FLASH_USER_START_ADDR;
    uint64_t* dataPtr = (uint64_t*)&dataStore;
    uint32_t dataSize = (sizeof(DataStore_t) + 7) / 8;
    
    for (uint32_t i = 0; i < dataSize; i++) {
        HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, Address, dataPtr[i]);
        Address += 8;
    }
    
    HAL_FLASH_Lock();
}

void DataManager_Load(void)
{
    DataStore_t* dataStore = (DataStore_t*)FLASH_USER_START_ADDR;
    
    uint8_t calculatedChecksum = CalculateChecksum((uint8_t*)dataStore, sizeof(DataStore_t) - 1);
    
    if (dataStore->checksum == calculatedChecksum) {
        memcpy(g_Digits, dataStore->digits, sizeof(g_Digits));
        g_DecimalPoint = dataStore->decimalPoint;
    } else {
        DataManager_Save();
    }
}

// 获取显示字符串（带小数点）
void DataManager_GetDisplayString(DataType type, char* buffer, uint8_t bufferSize)
{
    if (type >= DATA_TYPE_COUNT || bufferSize < 10) return;
    
    // 构建4位数字字符串
    char digits[5];
    for (int i = 0; i < 4; i++) {
        digits[i] = '0' + g_Digits[type][i];
    }
    digits[4] = '\0';
    
    if (g_DecimalPoint == 0) {
        snprintf(buffer, bufferSize, "%s Pa", digits);
    } else {
        // 插入小数点
        char integerPart[5] = {0};
        char decimalPart[5] = {0};
        
        strncpy(integerPart, digits, 4 - g_DecimalPoint);
        integerPart[4 - g_DecimalPoint] = '\0';
        
        strncpy(decimalPart, digits + (4 - g_DecimalPoint), g_DecimalPoint);
        decimalPart[g_DecimalPoint] = '\0';
        
        snprintf(buffer, bufferSize, "%s.%s Pa", integerPart, decimalPart);
    }
}

// 恢复出厂设置
void DataManager_FactoryReset(void)
{
    // 恢复默认数字值
    uint8_t defaultDigits[DATA_TYPE_COUNT][4] = {
        {4, 5, 6, 7},  // 高位报警: 4567
        {1, 0, 0, 0},  // 低位报警: 1000  
        {5, 0, 0, 0},  // 标定上限: 5000
        {0, 0, 0, 0},  // 标定下限: 0000
        {3, 4, 5, 6}   // 主显示值: 3456（这个不会被恢复）
    };
    
    // 只恢复前4个值（不包括主显示值）
    for (int i = 0; i < DATA_TYPE_COUNT - 1; i++) {
        for (int j = 0; j < 4; j++) {
            g_Digits[i][j] = defaultDigits[i][j];
        }
    }
    
    // 恢复小数点位
    g_DecimalPoint = 1;
    
    // 保存到Flash
    DataManager_Save();
}
