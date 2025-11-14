/*
* @file    
* @brief  
* File name:   BSP_delay.h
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

#ifndef __BSP_DELAY_H
#define __BSP_DELAY_H
#ifdef __cplusplus
extern "C" {
#endif
//////////////////////=======  CODE BEGIN  =========////////////////////////////


/*****************************************************************************/
/* Included header files                                                     */
/*****************************************************************************/
#ifndef _BSP_CONFIG_
//__________________________ F
#if defined (STM32F303xC)
#include "stm32f3xx_hal.h"
#endif
#if defined (STM32F103xB)
#include "stm32f1xx_hal.h"
#endif
	 
//__________________________ F0	 
#if defined (STM32F072xB) || defined (STM32F030x8)
#include "stm32f0xx_hal.h"
#endif
	 
//__________________________ L
#if defined (STM32L433xx) || defined (STM32L431xx)
#include "stm32l4xx_hal.h"
#endif
#if defined (STM32L151xB) || defined (STM32L151xBA)
#include "stm32l1xx_hal.h"
#endif
#if defined (STM32L053xx)
#include "stm32l0xx_hal.h"
#endif
//////////////////////////////////////////////////////////
	 
	 
#else	//////////////////////////////////////////////////
#include "BSP_pcb_config.h"
#endif

#if SYSTEM_SUPPORT_UCOS
#include "includes.h"					//ucos
#endif
	
	
	
	
/*****************************************************************************/
/* Public API functions                                                      */
/*****************************************************************************/
extern void BSP_Delay_Init(void);
extern void BSP_Delay_Ms(uint32_t nms);
extern void BSP_DelayUs(uint32_t nus);

extern uint8_t 	SysTick_IsTimeOut( uint32_t* pMicroTO );
extern void 	SysTick_SetTimeOut( uint32_t* pMicroTO,uint32_t timeout );
extern uint32_t SysTick_Differ( uint32_t origin, uint32_t present );


#ifdef __cplusplus
}
#endif

#endif /* __BSP_DELAY_H */





























