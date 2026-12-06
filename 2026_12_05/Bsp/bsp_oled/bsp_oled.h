/*
 * @Author: ChuHsiang
 * @Date: 2026-12-06 13:10:39
 * @Description: 
 */
#ifndef __BSP_OLED_H
#define __BSP_OLED_H

#include <stdint.h>
#include "stm32f10x.h"

/*******************************Definition**********************************/
#define OLED_W_SCL(x)  GPIO_WriteBit(GPIOB,GPIO_Pin_8,(BitAction)(x))
#define OLED_W_SDA(x)  GPIO_WriteBit(GPIOB,GPIO_Pin_9,(BitAction)(x))

void oled_Init(void);
void oled_Clear(void);
void oled_ShowChar(uint8_t Line,uint8_t Column,char Char);
void oled_ShowString(uint8_t Line,uint8_t Column,char* String);
void oled_ShowNum(uint8_t Line,uint8_t Column,uint32_t Number,uint8_t Length);
void oled_ShowSignedNum(uint8_t Line,uint8_t Column,int32_t Number,uint8_t Length);
void oled_ShowHexNum(uint8_t Line,uint8_t Column,uint32_t Number,uint8_t Length);
void oled_ShowBinNum(uint8_t Line,uint8_t Column,uint32_t Number,uint8_t Length);

#endif
