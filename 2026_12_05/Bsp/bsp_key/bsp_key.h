#ifndef __BSP_KEY_H
#define __BSP_KEY_H

#include "stm32f10x.h"
#include "bsp_delay.h"
#include <stdint.h>

/***************************Definition*******************/
#define KEY_CLK RCC_APB2Periph_GPIOB
#define KEY1_GPIO_PORT GPIOB
#define KEY1_GPIO_PIN  GPIO_Pin_1
#define KEY2_GPIO_PORT GPIOB
#define KEY2_GPIO_PIN  GPIO_Pin_11
#define KEY_PORT       GPIOB

typedef enum
{ Key_RESET = 0,
  Key_SET
}KeyAction;

/***************************Function*******************/
void key_Init(void);
uint8_t key_GetNum(void);

#endif
