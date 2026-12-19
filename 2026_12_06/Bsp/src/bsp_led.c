/*
 * @Author: ChuHsiang
 * @Date: 2026-12-18 13:50:15
 * @Description: 
 */
#include "bsp_led.h"

void LED_Init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOA,&GPIO_InitStruct);

    GPIO_SetBits(GPIOA,GPIO_Pin_0 | GPIO_Pin_1);
}

void LED1_On(void)
{
    GPIO_ResetBits(GPIOA,GPIO_Pin_0);
}

void LED1_Off(void)
{
    GPIO_SetBits(GPIOA,GPIO_Pin_0);
}

void LED1_Turn(void)
{
    if(GPIO_ReadOutputDataBit(GPIOA,GPIO_Pin_0) == 0)
    {
        GPIO_SetBits(GPIOA,GPIO_Pin_0);
    }else{
        GPIO_ResetBits(GPIOA,GPIO_Pin_0);
    }
}


void LED2_On(void)
{
    GPIO_ResetBits(GPIOA,GPIO_Pin_1);
}

void LED2_Off(void)
{
    GPIO_SetBits(GPIOA,GPIO_Pin_1);
}

void LED2_Turn(void)
{
    if(GPIO_ReadOutputDataBit(GPIOA,GPIO_Pin_1) == 0)
    {
        GPIO_SetBits(GPIOA,GPIO_Pin_1);
    }else{
        GPIO_ResetBits(GPIOA,GPIO_Pin_1);
    }
}


