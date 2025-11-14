/*
* @file    
* @brief  
* File name:   BSP_adc.h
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

******************************************************************************/

#ifndef __BSP_ADC_H
#define __BSP_ADC_H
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
#if defined (STM32F072xB)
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
#include "adc.h"
#include "dma.h"
	 
#else	//////////////////////////////////////////////////
#include "BSP_pcb_config.h"
#endif

/*****************************************************************************/
/* Public macros                                                            */
/*****************************************************************************/
#define ADC_CH_MAX			(3)		// 通道数量
#define ADC_EXPONENT 		(3)		// 采样指数
#define ADC_SIMPLE_NUM		(1<<ADC_EXPONENT)	// 采样次数
	
/*****************************************************************************/
/* Private constants & variables                                             */
/*****************************************************************************/


/*****************************************************************************/
/* Public constants & variables                                              */
/*****************************************************************************/


/*****************************************************************************/
/* Private API functions                                                     */
/*****************************************************************************/

	
/*****************************************************************************/
/* Public API functions                                                      */
/*****************************************************************************/
// DMA_ADC 
extern void  BSP_ADC_StartWithDMA(ADC_HandleTypeDef* hADC, DMA_HandleTypeDef* hDMA);
extern void  BSP_ADC_Stop(void);

extern uint16_t  BSP_ADC_GetCh(uint8_t channel);
extern uint16_t  BSP_ADC_GetCurrent(uint8_t channel);
extern uint16_t  BSP_ADC_GetVoltage(uint8_t channel);
extern uint16_t  BSP_ADC_GetTimes(void);
	
extern void BSP_ADC_Entel_Half(void);
extern void BSP_ADC_Exit_Half(void);

void ADC_Printf(void);

//////////////////////=======   CODE END   =========////////////////////////////
#ifdef __cplusplus
}
#endif

#endif /* __BSP_ADC_H */


