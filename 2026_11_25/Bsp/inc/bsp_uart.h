#ifndef __BSP_UART_H
#define __BSP_UART_H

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
#define UART1_CLK         RCC_APB2Periph_USART1
#define UART1_GPIO_CLK    RCC_APB2Periph_GPIOA
#define PORT_UART_TR      GPIOA
#define PIN_UART_TX       GPIO_Pin_9
#define PIN_UART_RX       GPIO_Pin_10

#define UART1_BAUD        9600
#define UART1_TX_BUF_SIZE  128
#define UART1_RX_BUF_SIZE  128




/*
**************************************************************************
*                                 函数
**************************************************************************
*/
void uart_Init(void);
void uart_SendByte(uint8_t Byte);
void uart_SendArray(uint8_t* Array,uint16_t Length);
void uart_SendString(char* String);
void uart_SendNumber(uint32_t Number,uint8_t Length);
void uart_Printf(char* format, ...);
uint8_t uart_GetRxFlag(void);
uint8_t uart_getRxData(void);

#endif

/**************************CopyRight(c) ChuHsiang  ***********************/
