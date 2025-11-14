/*******************************************************************************
* @file    BSP_drive.h
* @author  Waiman
* @version V1.0.0
* @date    21-January-2018
* @brief   Evaluation board specific configuration file.
********************************************************************************
* @attention
*
* <h2><center>&copy; COPYRIGHT 2018 Waiman </center></h2>
*
* Licensed under MCD-ST Liberty SW License Agreement V2, (the "License");
* You may not use this file except in compliance with the License.
* You may obtain a copy of the License at:
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*
*******************************************************************************/


#ifndef __BSP_DRIVE_H__
#define __BSP_DRIVE_H__
#ifdef __cplusplus
extern "C" {
#endif
//////////////////////=======  CODE BEGIN  =========////////////////////////////
	
	
/*****************************************************************************/
/* Included header files                                                     */
/*****************************************************************************/
/* Includes ------------------------------------------------------------------*/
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
#if defined (STM32L433xx)
#include "stm32l4xx_hal.h"
#endif
#if defined (STM32L151xB) || defined (STM32L151xBA)
#include "stm32l1xx_hal.h"
#endif
#if defined (STM32L053xx)
#include "stm32l0xx_hal.h"
#endif
//////////////////////////////////////////////////////////
#include "i2c.h"
//#include "spi.h"
#include "gpio.h" 
#include "BSP_debug.h"
#else	//////////////////////////////////////////////////
#include "BSP_pcb_config.h"
#endif
	

#define AS_EQUALBIT(a,b) 		((a & b) == b)	// 对应bit位置是否置位


/*****************************************************************************/
/* Public API functions                                                      */
/*****************************************************************************/
#if defined (__i2c_H)	// I2C

	uint8_t I2C_Write(uint8_t slaveAddress , uint8_t regAddress , uint8_t regData);
	uint8_t I2C_WriteBulk(uint8_t slaveAddress , uint8_t regAddress , uint8_t size , uint8_t *data);
	uint8_t I2C_Read(uint8_t slaveAddress , uint8_t regAddress);
	uint8_t I2C_ReadBulk(uint8_t slaveAddress , uint8_t regAddress , uint8_t size , uint8_t *data);
	void 	I2C_SeachDev(void);
#endif


#if defined (__spi_H)	// SPI

	uint8_t 			SPI_Byte(SPI_HandleTypeDef *hspi,uint8_t txData);
	HAL_StatusTypeDef 	SPI_Bulk(SPI_HandleTypeDef *hspi, uint8_t *txData, uint8_t *rxData, uint8_t size);
#endif

extern void BSP_GPIO_Config(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, uint32_t GPIO_Mode, uint32_t Pull_Speed);
extern void BSP_SetSWD( FunctionalState State );

#ifdef __cplusplus
}
#endif

#endif /* __BSP_DRIVE_H__ */
