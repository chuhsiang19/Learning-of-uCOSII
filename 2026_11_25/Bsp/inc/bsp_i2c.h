/*
 * @Author: ChuHsiang
 * @Date: 2026-12-07 09:28:02
 * @Description: 
 */
#ifndef __BSP_I2C_H
#define __BSP_I2C_H

/*
************************************************************************
*                                头文件
************************************************************************
*/
#include "bsp.h"


/*
************************************************************************
*                                宏定义
************************************************************************
*/
#define I2C_SCK_PORT   RCC_APB2Periph_GPIOB
//I2C引脚定义
#define I2C_SCL_PIN    GPIO_Pin_10
#define I2C_SDA_PIN    GPIO_Pin_11
#define I2C_GPIO_PORT  GPIOB


/*
************************************************************************
*                                函数
************************************************************************
*/
void i2c_Init(void);
void i2c_Start(void);
void i2c_Stop(void);
void i2c_SendByte(uint8_t Byte);
uint8_t i2c_ReceiveByte(void);
void i2c_SendAck(uint8_t AckBit);
uint8_t i2c_ReceiveAck(void);

#endif
