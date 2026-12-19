#ifndef __BSP_SERIAL_H__
#define __BSP_SERIAL_H__

#include "stm32f4xx.h"
#include <stdint.h>
#include <stdio.h>


void Bsp_Serial_Init(void);
void Bsp_Serial_SendByte(uint8_t byte);
void Bsp_Serial_SendString(char* str);
uint8_t Bsp_Serial_ReceiveByte(void);

#endif

