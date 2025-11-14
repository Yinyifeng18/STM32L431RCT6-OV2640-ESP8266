/**
******************************************************************************
* @file    BSP_uart.c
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


/*****************************************************************************/
/* Included header files                                                     */
/*****************************************************************************/
#include "BSP_uart.h"


/* USER CODE BEGIN Includes --------------------------------------------------*/


/*****************************************************************************/
/* 使用说明                                 							         */
/*****************************************************************************/
/*

//	在 main.c 串口初始化 MX_USART1_UART_Init(); 后的 USER CODE BEGIN 2 段内添加以下语句：
	BSP_UART_RingBuff_Init(&AtCmdUart, &huart1,
						   Uart1_RX_Buffer, Uart1_TX_Buffer,
						   USART_MAX_LEN, UART_MODE_DATA);


//  在main.c 主循环内添加以下语句，用于查询收到的数据
	BSP_UART_Polling(&AtCmdUart);


// 在 stm32f0xx_it.c 内 引用 BSP__uart.h 头文件 USER CODE BEGIN 0 后添加：
	#include "BSP_uart.h"


// 在对应的串口中断函数 USART1_IRQHandler 内添加以下语句：
	BSP_USART_IRQHandler(&AtCmdUart);
	return;

*/

/*****************************************************************************/
/* Private constants & variables                                             */
/*****************************************************************************/
const char AT_STR[]		= "AT";		// 0x4154
const uint16_t CR_STR	= 0x0A0D;//"\r\n";	 相反，高字节在前

uint8_t Uart1_RX_Buffer[USART_MAX_LEN];
uint8_t Uart1_TX_Buffer[USART_MAX_LEN];


UartBuff_TypeDef   AtCmdUart;


/*****************************************************************************/
/* Public API functions                                                      */
/*****************************************************************************/
void 	BSP_AddBuff(UartBuff_TypeDef *hAtUart);


/*****************************************************************************/
/* Public API functions                                                      */
/*****************************************************************************/


//=====================================================================//
//Description: BSP_UART_RingBuff_Init;
//Brief: 	 UART 打开中断，并设置UART 数据缓存 
//=====================================================================//
void BSP_UART_RingBuff_Init(UartBuff_TypeDef *hAtUart, UART_HandleTypeDef *huart,
							  uint8_t* rxbuff, uint8_t* txbuff, uint16_t buffLen, uint8_t mode)
{

	huart->pRxBuffPtr = rxbuff;
	huart->pTxBuffPtr = txbuff;
	
	huart->RxXferSize = 0;
	huart->TxXferSize = 0;
	
	huart->RxXferCount = 0;
	huart->TxXferCount = 0;
	
#if  defined (__STM32L1xx_HAL_H)	//  Cortex-M3
	huart->State = HAL_UART_STATE_BUSY_RX;
#elif defined (__STM32F1xx_HAL_H) || defined (__STM32F0xx_HAL_H) || defined (__STM32L0xx_HAL_H)  || defined (__STM32L4xx_HAL_H)
	huart->gState = HAL_UART_STATE_READY;
	huart->RxState = HAL_UART_STATE_BUSY_RX;
#endif
	
	hAtUart->pUART = huart;
	hAtUart->mode = mode;
	hAtUart->CmdStatus = 0;
	hAtUart->BufferLen = buffLen;
	
	__HAL_UART_ENABLE_IT(huart, UART_IT_RXNE);
	__HAL_UART_ENABLE_IT(huart, UART_IT_ERR);
}



//=====================================================================//
//Description: bUART_IT_TxEnd;
//Brief: 	 UART 中断处理调用函数 
//=====================================================================//
void bUART_IT_TxEnd(UartBuff_TypeDef *hAtUart)
{
	//UART_HandleTypeDef *huart = hAtUart->pUART;
}





//=====================================================================//
//Description: bUART_IT_Rx;
//Brief: 	 UART 中断处理调用函数 
//=====================================================================//
void bUART_IT_Rx(UartBuff_TypeDef *hAtUart, uint32_t errorflags)
{
	UART_HandleTypeDef *huart =hAtUart->pUART; 	
	
#if defined (__STM32F1xx_HAL_H) || defined (__STM32L1xx_HAL_H)	//  Cortex-M3
	uint8_t data = (uint8_t)(hAtUart->pUART->Instance->DR);
#elif defined (__STM32F0xx_HAL_H) || defined (__STM32L0xx_HAL_H) || defined (__STM32F3xx_HAL_H) || defined (__STM32L4xx_HAL_H)
	uint8_t data = (uint8_t)(huart->Instance->RDR);
#endif
	
	if(errorflags!=RESET)
	{
		// 错误数据不放入缓存
		return;
	}
	
	huart->pRxBuffPtr[huart->RxXferCount] = data;
	
	if(hAtUart->mode == UART_MODE_AT)
	{		
		if((data == (uint8_t)AT_STR[0]) && (hAtUart->CmdStatus==0))//判断指令第一字节
		{
			hAtUart->CmdStatus =  CMD_1ST;
			huart->pRxBuffPtr[0] = data;
			huart->RxXferSize=0;
			huart->RxXferCount=1;			
		}
		else if( (data == (uint8_t)AT_STR[1]) && (huart->RxXferCount==1) && 
				(hAtUart->CmdStatus ==  CMD_1ST) )	//判断指令第二字节
		{
			hAtUart->CmdStatus =  CMD_2ST;
			huart->RxXferCount++;
		}
		else if (hAtUart->CmdStatus ==  CMD_2ST)
		{
			huart->RxXferCount++;
			// 长度判断
			if (huart->RxXferCount>=hAtUart->BufferLen)
			{
				//超长
				hAtUart->CmdStatus=0;
				huart->RxXferCount=0;
			}else{		
				// 回车判断
				if(data == 0x0A){
					if(huart->pRxBuffPtr[huart->RxXferCount - 2]==0x0D)
					{
						BSP_AddBuff(hAtUart);
					}
				}
			}
			
		}else{
		}
	}else{	//____________ UART_MODE_DATA __________________________________//
		// 回车判断
		if(data == 0x0A)
		{
			if(huart->pRxBuffPtr[huart->RxXferCount - 1]==0x0D)
			{
				// 禁用idle中断避免重复进入
				__HAL_UART_DISABLE_IT(huart, UART_IT_IDLE);
				if (++huart->RxXferCount>=hAtUart->BufferLen) huart->RxXferCount=0;
				BSP_AddBuff(hAtUart);
				return;
			}
		}
		
		// 清IDLE标志 
#if defined (__STM32F1xx_HAL_H) || defined (__STM32L1xx_HAL_H)	//  Cortex-M3
		// 先读SR，再读DR ，清 IDLE | ORE | NE | FE | PE 
#elif defined (__STM32F0xx_HAL_H) || defined (__STM32L0xx_HAL_H)  || defined (__STM32L4xx_HAL_H)
	__HAL_UART_CLEAR_IT(huart, UART_CLEAR_IDLEF);
#endif
		// 打开idle中断
		__HAL_UART_ENABLE_IT(huart, UART_IT_IDLE);
		
		if (++huart->RxXferCount>=hAtUart->BufferLen) huart->RxXferCount=0;
	}
}



//=====================================================================//
//Description: bUART_IT_Idle;
//Brief: 	 UART 中断处理调用函数 
//=====================================================================//
void bUART_IT_Idle(UartBuff_TypeDef *hAtUart)
{
	UART_HandleTypeDef *huart =hAtUart->pUART; 
	__HAL_UART_DISABLE_IT(huart, UART_IT_IDLE);
	
	BSP_AddBuff(hAtUart);
}



//=====================================================================//
//Description: BSP_USART_IRQHandler;
//Brief: 	 UART 中断处理调用函数 
//=====================================================================//
void bUART_IT_Tx(UartBuff_TypeDef *hAtUart)
{
	UART_HandleTypeDef *huart = hAtUart->pUART;
	if (huart->TxXferCount != huart->TxXferSize )	// 未发送完成
	{	
#if defined (__STM32F1xx_HAL_H) || defined (__STM32L1xx_HAL_H)	//  Cortex-M3
		huart->Instance->DR = huart->pTxBuffPtr[huart->TxXferCount++];
#elif defined (__STM32F0xx_HAL_H) || defined (__STM32L0xx_HAL_H)  || defined (__STM32L4xx_HAL_H)
		huart->Instance->TDR = huart->pTxBuffPtr[huart->TxXferCount++];
#endif
		if (huart->TxXferCount >= hAtUart->BufferLen) huart->TxXferCount =0;
	}else{
		// 停止发送中断
		__HAL_UART_DISABLE_IT(huart, UART_IT_TXE);
		
#if  defined (__STM32L1xx_HAL_H)	//  Cortex-M3
	huart->State = HAL_UART_STATE_BUSY_RX;
#elif defined (__STM32F1xx_HAL_H) || defined (__STM32F0xx_HAL_H) || defined (__STM32L0xx_HAL_H) || defined (__STM32L4xx_HAL_H)
	huart->gState = HAL_UART_STATE_READY;
	huart->RxState = HAL_UART_STATE_BUSY_RX;
#endif
		
	}
}



//=====================================================================//
//Description: BSP_USART_IRQHandler;
//Brief: 	 UART 中断处理调用函数 
//=====================================================================//
void BSP_USART_IRQHandler(UartBuff_TypeDef *hAtUart)
{
	UART_HandleTypeDef *huart = hAtUart->pUART;
	
#if defined (__STM32F1xx_HAL_H) || defined (__STM32L1xx_HAL_H)	//  Cortex-M3
	uint32_t isrflags= READ_REG(huart->Instance->SR);
#elif defined (__STM32F0xx_HAL_H) || defined (__STM32L0xx_HAL_H) || defined (__STM32F3xx_HAL_H)  || defined (__STM32L4xx_HAL_H)
	uint32_t isrflags= READ_REG(huart->Instance->ISR);
#endif
	uint32_t cr1its  = READ_REG(huart->Instance->CR1);
	uint32_t cr2its  = READ_REG(huart->Instance->CR2);
	uint32_t cr3its  = READ_REG(huart->Instance->CR3);
	uint32_t errorflags;
	
	errorflags = isrflags & 0x0000000F;
	
#if defined (__STM32L4xx_HAL_H)
	// 清除 串口 Wakeup标志		2019-3-19
	if (((isrflags & USART_ISR_WUF) != RESET) && ((cr3its & USART_CR3_WUFIE) != RESET))
	{
		__HAL_UART_CLEAR_FLAG(huart, UART_CLEAR_WUF);
	}
#endif	
	
	if (errorflags != RESET)
	{//根据错误执行 
		/*清除所有错误标志 */
#if defined (__STM32F1xx_HAL_H) || defined (__STM32L1xx_HAL_H)	//  Cortex-M3
	// M3清错误标志，先读SR，再读DR ，清 IDLE | ORE | NE | FE | PE 
	uint32_t tmp= READ_REG(huart->Instance->SR);
	tmp += READ_REG(huart->Instance->DR);
#elif defined (__STM32F0xx_HAL_H) || defined (__STM32L0xx_HAL_H)  //Cortex-M0
	__HAL_UART_CLEAR_IT(huart, 0x0000000F);
#endif
		HAL_UART_ErrorCallback(huart);

		
      huart->ErrorCode |= HAL_UART_ERROR_PE;
	}
	
	//_______________________________________________________________________//
	//__  接收中断  _________________________________________________________//
	if(((isrflags & UART_FLAG_RXNE) != RESET) && ((cr1its & USART_CR1_RXNEIE) != RESET))
	{
		bUART_IT_Rx(hAtUart,errorflags);
		return;
	}
	
	//_______________________________________________________________________//
	//__  发送中断  _________________________________________________________//
	if(((isrflags & UART_FLAG_TXE) != RESET) && ((cr1its & USART_CR1_TXEIE) != RESET))
	{
		bUART_IT_Tx(hAtUart);
	}
	
	//_______________________________________________________________________//
	//__  接收完成中断  ______________________________________________________//
	if(((isrflags & UART_FLAG_TC) != RESET) && ((cr1its & USART_CR1_TCIE) != RESET))
	{
		bUART_IT_TxEnd(hAtUart);
		return;
	}
	
	
	//_______________________________________________________________________//
	//__  空闲中断  _________________________________________________________//
	if(((isrflags & UART_FLAG_IDLE) != RESET) && ((cr1its & USART_CR1_IDLEIE) != RESET))
	{
		bUART_IT_Idle(hAtUart);
		return;
	}
}



//=====================================================================//
//Description: BSP_UART_Entel_Half;
//Brief: 	 UART进入停机模式  
//=====================================================================//
void BSP_UART_Entel_Half(UartBuff_TypeDef *hAtUart)
{
	//	GPIO_InitTypeDef GPIO_InitStruct;
	// 等待发送完成
	UART_HandleTypeDef *huart = hAtUart->pUART;
	
	uint8_t timeout = 20;	//等待200ms
	while (huart->TxXferCount != huart->TxXferSize ){
		if (--timeout==0){
			// 强行停止串口,避免死循环
			break;
		}
		HAL_Delay(10);
	}
	
	/* Peripheral interrupt Deinit*/
	HAL_NVIC_DisableIRQ(USART1_IRQn);
	
	/* Peripheral clock disable */
	__HAL_RCC_USART1_CLK_DISABLE();
	__HAL_UART_DISABLE(huart);
	
	// 如需要RX唤醒 使能 RX IO上升中断
	//	GPIO_InitStruct.Pin = USART1_RX_Pin;
	//	GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
	//	GPIO_InitStruct.Pull = GPIO_PULLUP;
	//	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);	
	//
	//	HAL_NVIC_SetPriority(EXTI15_10_IRQn, 2, 0);
	//	HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
	//	__HAL_GPIO_EXTI_CLEAR_IT(GPIO_InitStruct.Pin);
}



//=====================================================================//
//Description: BSP_UART_Exit_Half;
//Brief: 	UART换醒目后，进入正常工作状态   
//=====================================================================//
void BSP_UART_Exit_Half(UartBuff_TypeDef *hAtUart)
{
	UART_HandleTypeDef *huart = hAtUart->pUART;
	//	GPIO_InitTypeDef GPIO_InitStruct;
	
	huart->RxXferSize = 0;
	huart->TxXferSize = 0;
	huart->RxXferCount = 0;
	huart->TxXferCount = 0;
	hAtUart->CmdStatus = 0;
	
	
#if  defined (__STM32L1xx_HAL_H)	//  Cortex-M3
	huart->State = HAL_UART_STATE_BUSY_RX;
#elif defined (__STM32F1xx_HAL_H) || defined (__STM32F0xx_HAL_H) || defined (__STM32L0xx_HAL_H)  //Cortex-M0
	huart->gState = HAL_UART_STATE_READY;
	huart->RxState = HAL_UART_STATE_BUSY_RX;
#endif
	
	//	GPIO_InitStruct.Pin = USART1_RX_Pin;
	//  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	//  GPIO_InitStruct.Pull = GPIO_NOPULL;
	//  HAL_GPIO_Init(USART1_RX_GPIO_Port, &GPIO_InitStruct);
	//MX_USART1_UART_Init();	//重新初始化
	
	__HAL_RCC_USART1_CLK_ENABLE();
	__HAL_UART_ENABLE(huart);
	HAL_NVIC_EnableIRQ(USART1_IRQn);
}



//=====================================================================//
//Description: BSP_AddBuff;
//Brief: 	添加一条数据流到缓存里,等待处理
//=====================================================================//
void BSP_AddBuff(UartBuff_TypeDef *hAtUart)
{
	UART_HandleTypeDef *huart = hAtUart->pUART;
	StrBuff_TypeDef *combuff = &hAtUart->CmbBuff[hAtUart->HandlePtr];
	uint16_t size;
	uint16_t freelen;
	if(huart->RxXferCount > huart->RxXferSize )	
	{
		size = huart->RxXferCount - huart->RxXferSize;
		memcpy(combuff->Buff, (huart->pRxBuffPtr + huart->RxXferSize), size);
		
	}else{ //跨越边界
		freelen = hAtUart->BufferLen - huart->RxXferSize;
		size = huart->RxXferCount + freelen;
		
		memcpy(combuff->Buff, (huart->pRxBuffPtr + huart->RxXferSize), freelen);
		memcpy((combuff->Buff + freelen), huart->pRxBuffPtr , huart->RxXferCount);
	}
	
	combuff->Len = size;
	
	if(++hAtUart->HandlePtr>=5) hAtUart->HandlePtr=0;
	
	//memset(huart->pRxBuffPtr,0,huart->RxXferCount);//填0
	huart->RxXferCount=0;
	huart->RxXferSize =0;
	hAtUart->CmdStatus =0;
}



//=====================================================================//
//Description: BSP_SendChar;
//Brief: 	发送一个字符，并打开串口中断  
//=====================================================================//
void BSP_SendChar(UartBuff_TypeDef *hAtUart, uint8_t ch)
{
	UART_HandleTypeDef *huart = hAtUart->pUART;
	huart->pTxBuffPtr[huart->TxXferSize]=ch;
	if( ++(huart->TxXferSize) >= hAtUart->BufferLen ) huart->TxXferSize=0;
	__HAL_UART_ENABLE_IT(huart, UART_IT_TXE);
}



//=====================================================================//
//Description: BSP_SendStr;
//Brief: 	发送字符串，并打开串口中断  
//=====================================================================//
void BSP_SendStr(UartBuff_TypeDef *hAtUart, uint8_t *str,uint16_t len)
{
	UART_HandleTypeDef *huart = hAtUart->pUART;
	uint16_t  freelen = hAtUart->BufferLen - huart->TxXferSize;
	if  (freelen >= len)	// 有足够空余空间
	{
		memcpy( (huart->pTxBuffPtr+huart->TxXferSize), str, len);
		huart->TxXferSize += len;
		if( huart->TxXferSize >= hAtUart->BufferLen ) huart->TxXferSize -= hAtUart->BufferLen;
	}else{		// 跨越边界,先填充尾部，再填充头部
		memcpy( (huart->pTxBuffPtr+huart->TxXferSize), str, freelen);
		huart->TxXferSize = len-freelen;
		memcpy( huart->pTxBuffPtr, (str+freelen), huart->TxXferSize);
		
	}  
	__HAL_UART_ENABLE_IT(huart, UART_IT_TXE);
}



//=====================================================================//
//Description: BSP_UART_Polling;
//Brief: 	系统中周期查询数据流缓存  
//=====================================================================//
void BSP_UART_Polling(UartBuff_TypeDef *hAtUart)
{
	//UART_HandleTypeDef *huart = hAtUart->pUART;
	StrBuff_TypeDef *combuff;

	while(hAtUart->HandlePtr != hAtUart->PresentPtr)
	{
		combuff = &hAtUart->CmbBuff[hAtUart->PresentPtr];
		// <* 处理串口的收据流，或解码AT指令 *>
		{
			BSP_UART_Callback(combuff->Buff,combuff->Len);
		}
		// <* END  *>
		if(++hAtUart->PresentPtr>=5) hAtUart->PresentPtr=0;
	}
	
}


//=====================================================================//
//Description: BSP_UART_Callback;
//Brief: 	处理字符串回调函数  
//=====================================================================//
__weak void BSP_UART_Callback(uint8_t *str,uint8_t len)
{
  BSP_SendStr(&AtCmdUart,str,len);
}


//=====================================================================//
//Description: ANO_F2I;
//Brief: 	匿名 float to uint8_t  
//=====================================================================//
void ANO_F2I(uint8_t *pint8, float f,uint8_t *len)
{
#if (ANO_DEBUG==1)	
	*pint8++ = BYTE3(f);
	*pint8++ = BYTE2(f);
	*pint8++ = BYTE1(f);
	*pint8 = BYTE0(f);
	*len +=4;
#endif
}

//=====================================================================//
//Description: ANO_F2I;
//Brief: 	匿名产生校验字节  
//=====================================================================//
uint8_t ANO_sum(uint8_t *pint8, uint8_t len)
{
	
	uint8_t sum=0;
	while(len-->0)
		sum += *pint8++;
	return sum;
}

//=====================================================================//
//Description: ANO_F2I;
//Brief: 	匿名 打印一组数据
//=====================================================================//
void BSP_ANO( uint16_t x,uint16_t y,uint16_t z,uint16_t f,uint16_t p,uint16_t d)
{
#if (ANO_DEBUG==1)
	uint8_t ano[64]={0};
	uint8_t fun = 0xF1;
	uint8_t cnt=0;
	
	ano[cnt++]=0xAA;
	ano[cnt++]=0xAA;// 指令头
	ano[cnt++]=fun; // 功能/帧
	ano[cnt++]=0;	// 长度
	
	ano[cnt++]= BYTE1(x);
	ano[cnt++]= BYTE0(x);
	ano[cnt++]= BYTE1(y);
	ano[cnt++]= BYTE0(y);
	ano[cnt++]= BYTE1(z);
	ano[cnt++]= BYTE0(z);
	ano[cnt++]= BYTE1(f);
	ano[cnt++]= BYTE0(f);
	ano[cnt++]= BYTE1(p);
	ano[cnt++]= BYTE0(p);
	ano[cnt++]= BYTE1(d);
	ano[cnt++]= BYTE0(d);
//	ANO_F2I( &ano[cnt],f,&cnt);
	ano[3]=cnt-4;	// 长度
	ano[cnt]=ANO_sum(ano,cnt); //校验
	cnt++;
	
	BSP_SendStr(&AtCmdUart,ano,cnt);
#endif
}
