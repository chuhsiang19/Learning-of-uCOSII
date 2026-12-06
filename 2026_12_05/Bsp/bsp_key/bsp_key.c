#include "bsp_key.h"

void key_Init(void)
{
    //开启时钟
    RCC_APB2PeriphClockCmd(KEY_CLK,ENABLE);

    //GPIO初始化
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStruct.GPIO_Pin = KEY1_GPIO_PIN | KEY2_GPIO_PIN;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(KEY_PORT,&GPIO_InitStruct);
}

/*
* @brief 按键获取键码
* @param 无
* @retval 按下按键的键码值，范围：0~2，返回0代表没有按键按下
*/
uint8_t key_GetNum(void)
{
    uint8_t keyNum = 0;//定义变量，默认键码值为0

    if(GPIO_ReadInputDataBit(GPIOB,KEY1_GPIO_PIN) == Key_RESET)
    {
        delay_ms(20);
        while(GPIO_ReadInputDataBit(GPIOB,KEY1_GPIO_PIN) == Key_RESET);
        delay_ms(20);
        keyNum = 1;
    }

    if(GPIO_ReadInputDataBit(GPIOB,KEY2_GPIO_PIN) == Key_RESET)
    {
        delay_ms(20);
        while(GPIO_ReadInputDataBit(GPIOB,KEY2_GPIO_PIN) == Key_RESET);
        delay_ms(20);
        keyNum = 2;
    }
}
