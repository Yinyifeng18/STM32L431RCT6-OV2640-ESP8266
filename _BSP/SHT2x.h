/**
  ******************************************************************************
  * @file    SHT2X.h
  * @author  Waiman
  * @version V1.0.0
  * @date    21-January-2018
  * @brief   Library for the SHT2x series of Sensirion sensors.
  * Supported devices:SHT20 / SHT21 / SHT25
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2013 Waiman </center></h2>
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
  ******************************************************************************
  */
 

#ifndef __SHT2X_H__
#define __SHT2X_H__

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
	 
#else	//////////////////////////////////////////////////
#include "BSP_pcb_config.h"
#endif






//  Address
#define SHT2xADDR   0x80

//  CRC
//const uint16_t POLYNOMIAL = 0x131;  //P(x)=x^8+x^5+x^4+1 = 100110001

// sensor commands
#define MEASUREMENT_T_HM     0xE3 // Temperature measurement, hold master
#define MEASUREMENT_RH_HM    0xE5 // Humidity measurement,  hold master
#define MEASUREMENT_T_POLL   0xF3 // Temperature measurement, no hold master, currently not used
#define MEASUREMENT_RH_POLL  0xF5 // Humidity measurement, no hold master, currently not used
#define USER_REG_W           0xE6 // write user register
#define USER_REG_R           0xE7 // read user register
#define SOFT_RESET           0xFE  // soft reset


#define SHT2x_HEATER_ON       0x04 // heater on
#define SHT2x_HEATER_OFF      0x00 // heater off
#define SHT2x_HEATER_MASK     0x04 // Mask for Heater bit(2) in user reg.

// sensor resolutions
typedef enum {
	SHT2x_RES_12_14BIT       = 0x00, // RH=12bit, T=14bit
	SHT2x_RES_8_12BIT        = 0x01, // RH= 8bit, T=12bit
	SHT2x_RES_10_13BIT       = 0x80, // RH=10bit, T=13bit
	SHT2x_RES_11_11BIT       = 0x81, // RH=11bit, T=11bit
	SHT2x_RES_MASK           = 0x81  // Mask for res. bits (7,0) in user reg.
} SHT2xResolution;


typedef enum {
  HAL_SHT2x_STATE_RESET      = 0x00,  /*!< SPI not yet initialized or disabled                */
  HAL_SHT2x_STATE_READY      = 0x01,  /*!< SPI initialized and ready for use                  */
  HAL_SHT2x_STATE_Temper     = 0x10,  /*!< SPI process is ongoing                             */
  HAL_SHT2x_STATE_Humi    	 = 0x20,  /*!< Data Transmission process is ongoing               */
} SHT2x_StateTypeDef;

typedef struct
{
	I2C_HandleTypeDef 	    *SHT_i2c;		
	SHT2xResolution			Resolutions;
	SHT2x_StateTypeDef 		Status;
}SHT_HandleTypeDef;



/* Public API functions  -----------------------------------------------------*/

extern 	SHT_HandleTypeDef hsht2x;

extern	HAL_StatusTypeDef SHT2x_CMD(uint8_t cmd);

extern	void BSP_SHT2X_Init(I2C_HandleTypeDef *I2C_interface);

extern	uint16_t readMeasure(void);
extern	float readRH(void);
extern	float readT(void);

extern	void setHeater(uint8_t on);

extern	uint8_t getResolution(void);
extern	void setResolution(SHT2xResolution resolution);

extern	uint8_t autoMeasure(float * th);

extern	void measureRH (void);
extern	void  measureT (void);
extern	void softReset (void);

#endif /* __SHT2x_H__ */

/********************** (C) COPYRIGHT Waiman *********  END OF FILE  *********/

