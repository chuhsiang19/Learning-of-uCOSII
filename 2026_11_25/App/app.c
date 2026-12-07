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
#include "includes.h"
#include "bsp_timer.h"

/* Private typedef -----------------------------------------------------------*/
// uint8_t ID;                                   //定义用于存放ID的变量
int16_t AX,AY,AZ,GX,GY,GZ;                    //定义用于存放各个数据的变量
/* Private define ------------------------------------------------------------*/
uint8_t RxData;                       //定义用于接收串口数据的变量

/* Private functions ---------------------------------------------------------*/


/**
  * @brief  Main program.
  * @param  None
  * @retval None
  */
int main(void)
{
  //串口初始化
	uart_Init();
	//MPU6050初始化
  mpu6050_Init();

  printf("uart_Init()\r\n");
  printf("mpu6050_Init()\r\n");


	while(1)
	{
    //获取MPU6050的ID
    printf("MPU6050 ID: %d\r\n",mpu6050_GetId());
    delay_ms(1000);

    //获取MPU6050的数据
    mpu6050_GetData(&AX,&AY,&AZ,&GX,&GY,&GZ);
    printf("AX: %d\r\n",AX);
    printf("AY: %d\r\n",AY);
    printf("AZ: %d\r\n",AZ);
    printf("GX: %d\r\n",GX);
    printf("GY: %d\r\n",GY);
    printf("GZ: %d\r\n",GZ);  
    delay_ms(1000);
	}
}


/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/
