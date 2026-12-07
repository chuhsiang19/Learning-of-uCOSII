#include "bsp_timer.h"

void timer_Init(void)
{
	//开启TIM2的时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	//配置时钟源
	//选择TIM2为内部时钟，若不调用此函数，TIM默认也为内部时钟
	TIM_InternalClockConfig(TIM2);
	
	//时基单元初始化
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct; //定义结构体变量
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;//时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;//计数器模式，选择向上计数
	TIM_TimeBaseInitStruct.TIM_Period = 10000 - 1;//计数周期，即ARR的值
	TIM_TimeBaseInitStruct.TIM_Prescaler = 7200 - 1;//预分频器，即PSC的值
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;//重复计数器，高级定时器用到
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);
	
	
	//中断输出配置
	TIM_ClearFlag(TIM2,TIM_FLAG_Update);                          //清除定时器更新标志位    TIM_TimeBaseInit函数末尾，手动产生了更新事件，若不清除此标识位，则开启中断后，会立刻进入一次中断；
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);                      //开启TIM2的更新中断
	//NVIC中断分组
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	//NVIC配置
	NVIC_InitTypeDef NVIC_InitStruct;                             //定义结构体变量
	NVIC_InitStruct.NVIC_IRQChannel = TIM2_IRQn ;                 //选择配置NVIC的TIM2线
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;				//指定NVIC线路的抢占优先级为2
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;								//指定NVIC线路的响应优先级为1
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;                  //指定NVIC线路使能
	NVIC_Init(&NVIC_InitStruct);                                  //将结构体变量交给NVIC_Init，配置NVIC外设
	
	//TIM使能
	TIM_Cmd(TIM2,ENABLE);//使能TIM2，定时器开始运行
}
