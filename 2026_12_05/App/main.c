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
#include "bsp_delay.h"
#include "bsp_oled.h"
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
   oled_Init();

   //OLED显示
   oled_ShowChar(1,1,'A');
   oled_ShowString(1,3,"HelloWorld!");
   oled_ShowNum(2,1,12345,5);
   oled_ShowSignedNum(2,7,-66,2);
   oled_ShowHexNum(3,1,0xAA55,4);
   oled_ShowBinNum(4,1,0xAA55,16);

   while(1)
   {
    
   }
}


/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/
