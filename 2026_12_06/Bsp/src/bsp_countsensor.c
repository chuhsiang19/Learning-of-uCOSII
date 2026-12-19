#include "bsp_countsensor.h"


uint16_t CountSensor_Count;                          //全局变量，用于计数
/**
 * 函 数 名 称 ：CountSensor_Init
 * 函 数 功 能：计数传感器初始化
 * 参       数：无
 * 返  回   值：无
*/
void CountSensor_Init(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG,ENABLE);//开启AFIO的时钟，外部中断必须开启AFIO的时钟


    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin=GPIO_Pin_14;
    GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IN;
    GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_UP;
    GPIO_Init(GPIOB,&GPIO_InitStruct);

    //AFIO选择中断引脚
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOB,EXTI_PinSource14);
    //EXTI初始化
    EXTI_InitTypeDef EXTI_InitStruct;                         //定义结构体变量
    EXTI_InitStruct.EXTI_Line = EXTI_Line14;                  //选择配置外部中断14号线
    EXTI_InitStruct.EXTI_LineCmd = ENABLE;                    //指定外部中断线使能
    EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;          //指定外部中断线为中断模式
    EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Falling;      //指定外部中断线为下降沿触发
    EXTI_Init(&EXTI_InitStruct);

    //NVIC中断分组
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);           //抢占优先级范围0~3,响应优先级范围0~3；此分组配置在整个工程中仅需调用一次
                                                              //若有多个中断，可以把此代码放在main函数内，while循环之前
                                                              //若调用多次配置分组的代码，则后续执行的配置会覆盖先执行的配置
    //NVIC配置
    NVIC_InitTypeDef NVIC_InitStruct;                         //定义结构体变量
    NVIC_InitStruct.NVIC_IRQChannel = EXTI15_10_IRQn;         //选择配置NVIC的EXTI15_10线
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;              //指定NVIC线路使能
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;    //指定NVIC线路的抢占优先级为1
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;           //指定NVIC线路的响应优先级为1
    NVIC_Init(&NVIC_InitStruct);                              //将结构体变量交给NVIC_Init，配置NVIC外设
}


uint16_t CountSensor_Get(void)
{
    return CountSensor_Count;
}

void EXTI15_10_IRQHandler(void)
{
  if(EXTI_GetITStatus(EXTI_Line14) == SET)
  {
    //如果出现数据乱跳现象，可再次判断引脚电平，以避免抖动
    if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_14) == 0)
    {
      CountSensor_Count++;                              //计数值自增一次
    }
    EXTI_ClearITPendingBit(EXTI_Line14);                //清除外部中断14号线的中断标志位
                                                        //中断标志位必须清除；否则中断将连续不断地触发，导致主程序卡死
  }
}
