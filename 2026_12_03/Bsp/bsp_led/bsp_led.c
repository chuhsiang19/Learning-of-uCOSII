#include "bsp_led.h"

void led_Init(void){
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LED_Port,&GPIO_InitStruct);
}

void led_On(uint16_t pin){
    GPIO_ResetBits(LED_Port,pin);
}

void led_Off(uint16_t pin){
    GPIO_SetBits(LED_Port,pin);
}

/*
* @description:翻转LED状态
* @para:
*/
void led_Toggle(uint16_t pin){

    if(GPIO_ReadOutputDataBit(LED_Port,pin) == SET){
        led_On(pin);
    }else{
        led_Off(pin);
    }
}

