/*
 * @Author: ChuHsiang
 * @Date: 2026-12-18 13:26:31
 * @Description: 
 */
#include "bsp_key.h"

void Key_Init(void)
{
	//????
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);

	//GPIO???
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_10;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);                                  //?PB1?PB10??????????
	
}

uint8_t Key_GetNum(void)
{
	uint8_t KeyNum = 0;                                                      //???????????0?

	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1) == 0)                         //?PB1????????????0??????1??
	{
		Delay_Ms(20);                                                        //????
		while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1) == 0);                 //??????
		Delay_Ms(20);                                                        //????
		KeyNum = 1;                                                          //????1
	}

	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_10) == 0)                        //?PB10????????????0??????2??
	{
		Delay_Ms(20);                                                        //????
		while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_10) == 0);                //??????
		Delay_Ms(20);                                                        //????
		KeyNum = 2;                                                          //????2
	}
	
	return KeyNum;                                                           //?????????????????if????????????0
}

