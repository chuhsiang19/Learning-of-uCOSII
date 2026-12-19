
#include "bsp.h"


/*
*********************************************************************************************************
*                                            BSP_CPU_ClkFreq()
*
* Description : Read CPU registers to determine the CPU clock frequency of the chip.
*
* Argument(s) : none.
*
* Return(s)   : The CPU clock frequency, in Hz.
*
* Caller(s)   : Application.
*
* Note(s)     : none.
*********************************************************************************************************
*/

//CPU_INT32U  BSP_CPU_ClkFreq (void)
//{
//    CPU_INT32U  hclk_freq;


//    hclk_freq = HAL_RCC_GetHCLKFreq();
//    return (hclk_freq);
//}


CPU_INT32U  BSP_CPU_ClkFreq (void)
{
		CPU_INT32U  hclk_freq;
    RCC_ClocksTypeDef  rcc_clocks;
		RCC_GetClocksFreq(&rcc_clocks);

    hclk_freq = ((CPU_INT32U)rcc_clocks.HCLK_Frequency);
	

    return (hclk_freq);
}


void BSP_Init(void)
{
  LED_Init();
  Bsp_Serial_Init();
}


