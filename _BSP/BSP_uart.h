/**
  ******************************************************************************
  * @file    BSP_uart.h
  * @author  Waiman
  * @version V1.0.0
  * @date    21-January-2018
  * @brief   Evaluation board specific configuration file.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __BSP_UART_H__
#define __BSP_UART_H__

#ifdef __cplusplus
 extern "C" {
#endif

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
#if defined (STM32L431xx)
#include "stm32l4xx_hal.h"
#endif
#if defined (STM32L151xB) || defined (STM32L151xBA)
#include "stm32l1xx_hal.h"
#endif
#if defined (STM32L053xx)
#include "stm32l0xx_hal.h"
#endif
//////////////////////////////////////////////////////////
#include <string.h>
#include "usart.h"
	 
#else	//////////////////////////////////////////////////
#include "BSP_pcb_config.h"
#endif




/*****************************************************************************/
/* Public macros                                                            */
/*****************************************************************************/
#define CMD_1ST      ((uint8_t)0X01)
#define CMD_2ST      ((uint8_t)0X02)
#define CMD_3ST      ((uint8_t)0X04)
#define CMD_4ST      ((uint8_t)0X08)  
	  
	
#define DMA_CNDTRX(__HANDLE__)		((__HANDLE__).hdmarx->Instance->CNDTR)
#define DMA_CNDTTX(__HANDLE__)		((__HANDLE__).hdmatx->Instance->CNDTR)
	 
#define USART_LEN(X)    (X & 0x0FFF)
#define USART_MAX_LEN 	((uint16_t)1024)
#define CMD_MAX_LEN  	((uint16_t)128)
	 
#define UART_MODE_AT      ((uint8_t)0X00)  
#define UART_MODE_DATA    ((uint8_t)0X01)  
	 
	 
	 

/*****************************************************************************/
/* Public constants & variables                                              */
/*****************************************************************************/

typedef struct
{
  uint16_t        Len;        				/*!< Buffer Len   	*/
  uint8_t         Buff[CMD_MAX_LEN];    	/*!< Buffer */
}StrBuff_TypeDef;


typedef struct
{
	StrBuff_TypeDef   CmbBuff[5];     		/*!< Buffer 		*/
	
	UART_HandleTypeDef		*pUART;       	/*!< 串口  			*/
	
	uint8_t 			mode;			/*!< AT模式，还是数据模式*/
	uint8_t 			CmdStatus;		/*!< AT指令解析状态 	*/
	uint16_t 			BufferLen;		/*!< 数据长度  		*/
	uint16_t   			PresentPtr;     /*!< 当前处理指针 	*/
	__IO uint16_t 		HandlePtr;      /*!< 需要处理指针   	*/
}UartBuff_TypeDef;



extern  uint8_t Uart1_RX_Buffer[USART_MAX_LEN];
extern  uint8_t Uart1_TX_Buffer[USART_MAX_LEN];


extern  const char AT_STR[];	
extern  const uint16_t CR_STR;

extern  UartBuff_TypeDef   AtCmdUart;


extern  const char AT_STR[];		// 0x4154
extern  const uint16_t CR_STR;		//"\r\n";	 相反，高字节在前

/*****************************************************************************/
/* Public API functions                                                      */
/*****************************************************************************/
extern void 	BSP_UART_RingBuff_Init(UartBuff_TypeDef *hAtUart, UART_HandleTypeDef *uart,
									   uint8_t* rxbuff, uint8_t* txbuff, uint16_t buffLen, uint8_t mode);

// 以下函数 放入 stm32xxxx_it.c 内的串口中断
extern void 	BSP_USART_IRQHandler(UartBuff_TypeDef *hAtUart);

extern void 	BSP_UART_Entel_Half(UartBuff_TypeDef *hAtUart);
extern void 	BSP_UART_Exit_Half(UartBuff_TypeDef *hAtUart);

extern void 	BSP_SendChar(UartBuff_TypeDef *hAtUart, uint8_t ch);
extern void 	BSP_SendStr(UartBuff_TypeDef *hAtUart, uint8_t *str,uint16_t len);
extern void 	BSP_UART_Polling(UartBuff_TypeDef *hAtUart);
extern void 	BSP_UART_Callback(uint8_t *str,uint8_t len);

extern void 	BSP_ANO( uint16_t x,uint16_t y,uint16_t z,uint16_t f,uint16_t p,uint16_t d);


//////////////////////=======   CODE END   =========////////////////////////////
#ifdef __cplusplus
}
#endif

#endif /* __BSP_UART_H__ */

