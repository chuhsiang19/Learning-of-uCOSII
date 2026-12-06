/*
 * @Author: ChuHsiang
 * @Date: 2026-12-05 16:45:46
 * @Description: 
 */
#include "bsp_led.h"

void led_Init(void){
    RCC_APB2PeriphClockCmd(LED_CLK,ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin = LED1_PIN | LED2_PIN | LED3_PIN | LED4_PIN | LED5_PIN | LED6_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LED_PORT,&GPIO_InitStruct);
}

void led_On(uint16_t pin){
    GPIO_ResetBits(LED_PORT,pin);
}

void led_Off(uint16_t pin){
    GPIO_SetBits(LED_PORT,pin);
}

void led_Toggle(uint16_t pin){
    if(GPIO_ReadOutputDataBit(LED_PORT,pin) == SET){
        led_On(pin);
    }else{
        led_Off(pin);
    }
}
