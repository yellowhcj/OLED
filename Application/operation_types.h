#ifndef __OPERATION_TYPES_H
#define __OPERATION_TYPES_H

#include "data_manager.h"

// 操作类型定义
typedef enum {
    OP_NONE = 0,
    OP_SAVE_VALUE,
    OP_SAVE_DECIMAL,
    OP_FACTORY_RESET
} OperationType;

// 数值操作数据
typedef struct {
    DataType dataType;
    uint8_t digits[4];
} ValueOperationData;

// 小数点操作数据  
typedef struct {
    uint8_t decimalPoint;
} DecimalOperationData;

// 联合体用于传递不同类型的数据
typedef union {
    ValueOperationData valueData;
    DecimalOperationData decimalData;
} OperationData;

#endif