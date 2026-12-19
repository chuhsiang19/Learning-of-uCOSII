/*
 * @Author: ChuHsiang
 * @Date: 2026-12-18 14:20:49
 * @Description: 
 */
#ifndef __BSP_LIGHT_H__
#define __BSP_LIGHT_H__

#include "stm32f4xx.h"

void LightSensor_Init(void);
uint8_t LightSensor_Get(void);

#endif
