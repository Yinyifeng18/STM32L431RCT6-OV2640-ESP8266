/*
* @file    
* @brief  
* File name:   BSP_delay.c
* $Revision:    
* $Date:
* Traceability information:  
* Deviation(s) from standards:  

 Copyright (c) 2017, Waiman
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.

 */


/*****************************************************************************/
/* Included header files                                                     */
/*****************************************************************************/
#include "BSP_delay.h"



/*****************************************************************************/
/* Private macros                                                            */
/*****************************************************************************/
#ifndef UINT32_MAX
#define UINT32_MAX ((uint32_t)(0)-1)
#endif



/*****************************************************************************/
/* Private constants & variables                                             */
/*****************************************************************************/
static uint8_t  fac_us=0;  //us延时倍乘数



/*****************************************************************************/
/* Public API functions                                                      */
/*****************************************************************************/


//=====================================================================//
// Function Name : delay_init
// Description   : 初始化延时参数
// Input         : None.
// Output        : None.
// Return value  :
//=====================================================================//
void BSP_Delay_Init(void)
{
  // ST默认使用HCLK时钟作为SysTick时钟
  // 官方HAL库正常不使用8分频
  // 默认SysTick->CTRL = 0x00 00 00 07
    if(SysTick->CTRL & SYSTICK_CLKSOURCE_HCLK){ // 根据分频设置，选择us节拍数
        fac_us=HAL_RCC_GetHCLKFreq()/1000000UL;
    }else{
        fac_us=HAL_RCC_GetHCLKFreq()/8000000UL;
    }
}



//=====================================================================//
// Function Name : delay_us
// Description   : us延时函数
// Input         : 时间，单位us
//=====================================================================//
void BSP_DelayUs(uint32_t nus)
{
	uint32_t ticks;
	uint32_t told,tnow,tcnt=0;
	uint32_t reload=SysTick->LOAD;	//LOAD的值
	ticks=nus*fac_us-10; 			//需要的节拍数
	tcnt=0;
	told=SysTick->VAL;        	//刚进入时的计数器值
	while(1)
	{
		tnow=SysTick->VAL;
		if(tnow!=told)
		{
			if(tnow<told)tcnt+=told-tnow;//这里注意一下SYSTICK是一个递减的计数器就可以了.
			else tcnt+=reload-tnow+told;
			told=tnow;
			if(tcnt>=ticks)break;//时间超过/等于要延迟的时间,则退出.
		}
	};
}



//=====================================================================//
// Function Name : delay_ms
// Description   : ms延时函数
// Input         : 时间，单位ms
//=====================================================================//
void BSP_Delay_Ms(uint32_t nms)
{
#ifdef _CMSIS_OS_H // 使用FreeRTOS
	osDelay(nms);
#else
	HAL_Delay(nms);
#endif
}



//=====================================================================//
//Description: SysTick_SetTimeOut
//Brief: 设置超时时间
//Input: pMicroTO=存放时间变量的地址（指针）		timeout=延时时间ms
//=====================================================================//
void SysTick_SetTimeOut( uint32_t* pMicroTO, uint32_t timeout )
{
	*pMicroTO = HAL_GetTick() + timeout;	// 无符号数溢出不用处理
}



//=====================================================================//
//Description: SysTick_Differ
//Brief: 返回时间差
//Input: origin=起点时间		present=当前时间/到达
//Return:  两个时间的差值   
//=====================================================================//
uint32_t SysTick_Differ( uint32_t origin, uint32_t present )
{
	uint32_t microDif = (present > origin) ? (present - origin) : (UINT32_MAX - origin + present);
	return microDif;
}



//=====================================================================//
//Description: SysTick_IsTimeOut; 	
//Brief: 	判断是否超时
//Input: pMicroTO=存放时间变量的地址（指针）
//Return:      
//LastEdit:    
//Example:     
//Result:      
//=====================================================================//
uint8_t SysTick_IsTimeOut( uint32_t* pMicroTO )
{
    uint32_t microNew =  HAL_GetTick();
    uint32_t microDif = (*pMicroTO > microNew) ? (*pMicroTO - microNew) : (microNew - *pMicroTO);

    //must be set to less than half the range of u32(sys_ticks type).
    if( (UINT32_MAX>>1) < microDif )  
        return (*pMicroTO >  microNew) ? (1) : (0);
    else
        return (*pMicroTO <= microNew) ? (1) : (0);
}

