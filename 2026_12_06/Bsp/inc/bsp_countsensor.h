#ifndef __BSP_COUNTSENSOR_H__
#define __BSP_COUNTSENSOR_H__

#include "stm32f4xx.h"
#include <stdint.h>
#include <stdio.h>



void CountSensor_Init(void);
uint16_t CountSensor_Get(void);

#endif
