#ifndef __BSP_LED_H
#define __BSP_LED_H

#include "stm32f10x.h"

/*******************************Definition*****************************/
#define LED_Port GPIOA
#define LED01    GPIO_Pin_0
#define LED02    GPIO_Pin_1
#define LED03    GPIO_Pin_2

/*******************************Function******************************/
void led_Init(void);
void led_On(uint16_t pin);
void led_Off(uint16_t pin);
void led_Toggle(uint16_t pin);

#endif
