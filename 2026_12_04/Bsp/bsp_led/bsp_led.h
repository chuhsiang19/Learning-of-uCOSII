#ifndef __BSP_LED_H
#define __BSP_LED_H

#include "stm32f10x.h"

/***************************Definition**********************/
#define LED_CLK   RCC_APB2Periph_GPIOA
#define LED_PORT  GPIOA
#define LED1_PORT GPIOA
#define LED1_PIN  GPIO_Pin_0
#define LED2_PORT GPIOA
#define LED2_PIN  GPIO_Pin_1
#define LED3_PORT GPIOA
#define LED3_PIN  GPIO_Pin_2
#define LED4_PORT GPIOA
#define LED4_PIN  GPIO_Pin_3
#define LED5_PORT GPIOA
#define LED5_PIN  GPIO_Pin_4
#define LED6_PORT GPIOA
#define LED6_PIN  GPIO_Pin_5


void led_Init(void);
void led_On(uint16_t pin);
void led_Off(uint16_t pin);
void led_Toggle(uint16_t);

#endif
