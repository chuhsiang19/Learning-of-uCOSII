/*
 * @Author: ChuHsiang
 * @Date: 2026-12-18 14:37:52
 * @Description: 
 */

/**
  ******************************************************************************
  * 模块名称    ：任务建立及其相应的任务函数
  * 文件名称    ：app.c
  * 版    本    ：V1.0
  * 说    明
  * 修改记录    ：
  *     版本号     日期            作者               说明
  *      V1.0   2026-12-02      ChuHsiang
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "includes.h"
#include "bsp.h"



/*
*********************************************************************************
*                                     任务栈
*********************************************************************************
*/
//定义每个任务的堆栈空间，app_cfg.h文件中宏定义栈大小


/*
*********************************************************************************
*                                    函数声明
*********************************************************************************
*/

static void App_DispScr_SignOn(void);
static void App_TaskStart(void* p_arg);

/*
*********************************************************************************
*                                     变量
*********************************************************************************
*/
static OS_STK App_TaskStartStk[APP_TASK_START_STK_SIZE];






/** @addtogroup Template_Project
  * @{
  */ 

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/


/* Private function prototypes -----------------------------------------------*/


/* Private functions ---------------------------------------------------------*/

void TestPrint(void)
{
  printf("OSRunning = %d. \r\n",OSRunning);
  printf("--test for handler-- \r\n");
}

/*
*********************************************************************************
  函 数 名  ：main
	功能说明  ：标准C程序入口
	形    参  ：无
	返 回 值  ：无
*********************************************************************************
*/

// uint8_t KeyNum = 0;
int main(void)
{
  CPU_INT08U os_err;
  CPU_IntDis();
  OSInit();

	BSP_Init();
// INT8U  OSTaskCreate (void   (*task)(void *p_arg),
//                      void    *p_arg,
//                      OS_STK  *ptos,
//                      INT8U    prio)
  printf("OS Init Ok! \r\n");
  os_err = OSTaskCreate((void (*)(void*)) App_TaskStart,
                        (void *)0,
                        (OS_STK*)&App_TaskStartStk[APP_TASK_START_STK_SIZE - 1],
                        (INT8U)APP_TASK_START_PRIO);
  printf("Create App_TaskStart ok! \r\n");
#if (OS_TASK_NAME_SIZE >= 11)
	OSTaskNameSet(APP_TASK_START_PRIO, (CPU_INT08U *) "Start Task", &os_err);
#endif

  

  // CountSensor_Init();
  // Bsp_Serial_Init();


      
  /* Infinite loop */
  // while (1)
  // {
  //   printf("%d \r\n",CountSensor_Get());
  //   printf("hello usart\r\n");
  //   Delay_Ms(1000);
  // }
  OSTimeSet(0);
  OSStart();
}



/*
*********************************************************************************
    函 数 名  ：AppTaskStart
	功能说明  ：这是一个启动任务，在多任务系统启动后，必须初始化滴答计数器(在BSP_Init中实现)
	            实现灯状态控制
	形    参  ：p_arg 是在创建该任务时传递的形参
	返 回 值  ：无
*********************************************************************************
*/
static  void App_TaskStart(void* p_arg)
{
	OS_CPU_SysTickInit(100000);                                       /* Initialize the SysTick.       */

#if (OS_TASK_STAT_EN > 0)
   	OSStatInit();                                               /* Determine CPU capacity.                              */
#endif
	
   	while (DEF_TRUE)
   	{
      	// GPIO_WriteBit(GPIOC, GPIO_Pin_13, (BitAction)1);
        LED1_On();
      	OSTimeDlyHMSM(0, 0, 0, 2);
      	// GPIO_WriteBit(GPIOC, GPIO_Pin_13, (BitAction)0);
        LED1_Off();
      	OSTimeDlyHMSM(0, 0, 0, 2);
        App_DispScr_SignOn();
   	}
}


/*static void AppTaskStart(void* p_arg)
{
	//仅用于避免编译器告警，编译器不会产生任何目标代码
	(void)p_arg;
	
	//BSP初始化。 BSP=Board Support Package 板级支持包，可以理解为底层驱动
	//CPU_Init();
	//bsp_Init();
	//BSP_Tick_Init();

    //检测CPU能力，统计模块初始化。该函数将检测最低CPU占有率
#if (OS_TASK_STAT_EN > 0)
	OSStatInit();
#endif

#ifdef CPU_CFG_INT_DIS_MEAS_EN
    CPU_IntDisMeasMaxCurReset();
#endif

#ifndef DEBUG
    EnableWatchdog();
#endif

    //创建应用程序的任务
    //AppTaskCreate();
	
	//Systick_Init();
	
	
}*/

/*
*********************************************************************************************************
*                                          App_DispScr_SignOn()
* 说        明：通过USART显示uC/OS-II信息
* 参        数：无
* 返   回   值：无
* Caller   : App_TaskKbd().
* 笔        记：无
*********************************************************************************************************
*/
static  void App_DispScr_SignOn(void)
{
   printf("\r\n  Micrium uC/OS-II  \r\n");
   printf("  ST STM32 (Cortex-M3)\r\n\r\n");

   printf("  uC/OS-II:  V%ld.%ld%ld\r\n", OSVersion() / 100,
      (OSVersion() % 100) / 10, (OSVersion() % 10));
   printf("  TickRate: %ld  \r\n", OS_TICKS_PER_SEC);
   printf("  CPU Usage: %ld%    \r\n", OSCPUUsage);
   printf("  CPU Speed:%ld MHz  \r\n", BSP_CPU_ClkFreq() / 1000000L);
   printf("  #Ticks: %ld  \r\n", OSTime);
   printf("  #CtxSw: %ld  \r\n\r\n", OSCtxSwCtr);
}

/*void Delay(__IO uint32_t nTime)
{ 
  uwTimingDelay = nTime;

  while(uwTimingDelay != 0);
}*/


/*void TimingDelay_Decrement(void)
{
  if (uwTimingDelay != 0x00)
  { 
    uwTimingDelay--;
  }
}*/

#ifdef  USE_FULL_ASSERT
void assert_failed(uint8_t* file, uint32_t line)
{ 
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

  /* Infinite loop */
  while (1)
  {
  }
}
#endif




/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

