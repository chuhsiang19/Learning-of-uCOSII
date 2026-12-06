/*
 * @Author: ChuHsiang
 * @Date: 2026-12-04 16:31:23
 * @Description: 
 */
/**
  ******************************************************************************
  * @file    Project/STM32F10x_StdPeriph_Template/main.c 
  * @author  MCD Application Team
  * @version V3.5.0
  * @date    08-April-2011
  * @brief   Main program body
  ******************************************************************************
  * @attention
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */  

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"                  // Device header
#include "bsp_led.h"
#include "bsp_delay.h"
#include "bsp_key.h"
#include <stdio.h>

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/


/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Main program.
  * @param  None
  * @retval None
  */
int main(void)
{
    led_Init();


    // while (1)
    // {
    //   GPIO_Write(GPIOA,~0x0001);//0000 0000 0000 0001,PA0引脚为低电平，其他引脚均为高电平
    //   delay_ms(500);
    //   GPIO_Write(GPIOA,~0x0002);//0000 0000 0000 0001,PA0引脚为低电平，其他引脚均为高电平
    //   delay_ms(500);
    //   GPIO_Write(GPIOA,~0x0004);//0000 0000 0000 0001,PA0引脚为低电平，其他引脚均为高电平
    //   delay_ms(500);
    //   GPIO_Write(GPIOA,~0x0008);//0000 0000 0000 0001,PA0引脚为低电平，其他引脚均为高电平
    //   delay_ms(500);
    //   GPIO_Write(GPIOA,~0x0010);//0000 0000 0000 0001,PA0引脚为低电平，其他引脚均为高电平
    //   delay_ms(500);
    //   GPIO_Write(GPIOA,~0x0020);//0000 0000 0000 0001,PA0引脚为低电平，其他引脚均为高电平
    //   delay_ms(500);
    // }

    // while(1)
    // {
    //   led_On(LED1_PIN);
    //   delay_ms(500);
    //   led_Off(LED1_PIN);
    //   delay_ms(500);
    //   led_On(LED2_PIN);
    //   delay_ms(500);
    //   led_Off(LED2_PIN);
    //   delay_ms(500);
    //   led_On(LED3_PIN);
    //   delay_ms(500);
    //   led_Off(LED3_PIN);
    //   delay_ms(500);
    //   led_On(LED4_PIN);
    //   delay_ms(500);
    //   led_Off(LED4_PIN);
    //   delay_ms(500);
    //   led_On(LED5_PIN);
    //   delay_ms(500);
    //   led_Off(LED5_PIN);
    //   delay_ms(500);
    //   led_On(LED6_PIN);
    //   delay_ms(500);
    //   led_Off(LED6_PIN);
    //   delay_ms(500);
    // }

    key_Init();

    uint8_t keyNum;
    while(1)
    {
      keyNum = key_GetNum();//获取按键键码

      if(keyNum == 1)
      {
        led_Toggle(LED1_PIN);
      }

      if(keyNum == 2)
      {
        led_Toggle(LED2_PIN);
      }
    }
}


/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/
