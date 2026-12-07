#include "bsp_delay.h"

/*
* @brief: 延时函数微秒
* @paramter: us  微秒数
*/
void delay_us(uint16_t us)
{
    SysTick->LOAD = 72 * us;
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_CLKSOURCE_Msk;
    while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0);
    SysTick->CTRL = 0;
}

/*
* @brief: 延时函数毫秒
* @paramter: ms  毫秒数
*/
void delay_ms(uint16_t ms)
{
    while(ms--)
    {
        delay_us(1000);
    }
}

/*
@brief: 延时函数秒
@paramter: s  秒数
*/
void delay_s(uint16_t s)
{
    while(s--)
    {
        delay_ms(1000);
    }
}

