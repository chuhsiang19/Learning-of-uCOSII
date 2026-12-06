/*
 * @Author: ChuHsiang
 * @Date: 2026-12-05 16:52:44
 * @Description: 
 */
#ifndef __BSP_DELAY_H
#define __BSP_DELAY_H

#include "stm32f10x.h"
#include <stdint.h>

void delay_us(uint16_t us);
void delay_ms(uint16_t ms);
void delay_s(uint16_t s);


#endif
