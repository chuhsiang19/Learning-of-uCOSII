#include "bsp_serial.h"

void Bsp_Serial_Init(void)
{
    //1.时钟使能  -- USART1在APB2上，GPIOA在AHB1上
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE); //开启GPIOA时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE); //开启USART1时钟

    //2.引脚复用映射
    GPIO_PinAFConfig(GPIOA,GPIO_PinSource9,GPIO_AF_USART1);   //TX
    GPIO_PinAFConfig(GPIOA,GPIO_PinSource10,GPIO_AF_USART1);  //RX
    //3.GPIO初始化
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA,&GPIO_InitStruct);
    //4.USART1初始化
    USART_InitTypeDef USART_InitStruct;
    USART_InitStruct.USART_BaudRate = 9600;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART1,&USART_InitStruct);
    //5.使能USART1
    USART_Cmd(USART1,ENABLE);
}

void Bsp_Serial_SendByte(uint8_t byte)
{
    USART_SendData(USART1,byte);
    while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);//等待发送完成
    //下次写入数据寄存器会自动清除发送完成标志位，故此循环后，无需清除标志位
}


void Bsp_Serial_SendString(char* str)
{
    uint8_t i;
    for(i = 0; str[i] != '\0'; i++)
    {
        Bsp_Serial_SendByte(str[i]);        //依次调用Bsp_Serial_SendByte发送每个字节数据
    }
}

uint8_t Bsp_Serial_ReceiveByte(void)
{
    while(USART_GetFlagStatus(USART1,USART_FLAG_RXNE) == RESET);
    return (uint8_t)USART_ReceiveData(USART1);
}

int fputc(int ch,FILE *f)
{
    while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
    USART_SendData(USART1,(uint8_t)ch);

    return ch;
}
