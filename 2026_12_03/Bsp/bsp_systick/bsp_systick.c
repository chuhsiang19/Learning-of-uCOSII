/*
 * @Author: ChuHsiang
 * @Date: 2026-12-04 16:41:47
 * @Description: 
 */
#include "bsp_systick.h"

// void systick_Init(){
//     //1.配置时钟源 1=AHB,0=AHB/8
//     SysTick->CTRL |= SysTick_CTRL_CLKSOURCE;
//     //2.使能中断
//     SysTick->CTRL |= SysTick_CTRL_TICKINT;
//     //3.定时器1ms产生一次中断
//     SysTick->LOAD = 72000-1;
//     //4.使能定时器
//     SysTick->CTRL |= SysTick_CTRL_ENABLE;
// }



void delay_us(uint32_t us){
    SysTick->LOAD = 72*us;
    SysTick->VAL = 0x00;
    SysTick->CTRL = 0x00000005;
    //等待计数到0
    while(!(SysTick->CTRL & 0x00010000));
    SysTick->CTRL = 0x00000004;
}

void delay_ms(uint32_t ms){
    while(ms--){
        delay_us(1000);
    }
}

void delay_s(uint32_t s){
    while(s--){
        delay_ms(1000);
    }
}
