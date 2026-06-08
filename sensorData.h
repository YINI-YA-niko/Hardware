#ifndef __SENSORDATA_H
#define __SENSORDATA_H

#include "stm32f10x.h"

typedef struct {
    uint8_t  temperature;    // 温度
    uint8_t  humidity;       // 湿度
    float    mq2_ppm;        // MQ2 浓度(ppm)
    uint16_t light_adc;      // 光照 ADC 原始值（AD_Value[0]）
} SensorData_t;

extern SensorData_t g_sensor;   // 全局传感器数据


#endif
