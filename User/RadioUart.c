/*!
 ***************************************************************************************
 *
 *  Copyright ? 2017-2018 yifneg. All Rights Reserved.
 *
 * \file      RadioUart.c
 * \author    yifeng
 * \version   1.0
 * \date      2024年5月15日
 * \brief     无线通信处理源程序
 *
 *--------------------------------------------------------------------------------------
 * \attention
 *
 *
 ***************************************************************************************
 */

/*****************************************************************************************
 change history: 
    1.date  : 2024年5月15日
      author: yifeng
      change: create file

*****************************************************************************************/


/*========================================================================================
                                 本源程序包括的头文件                                     
建议：包含本项目的文件使用 #include "文件名.扩展名"，                                   
      包含系统库的文件使用 #include <文件名.扩展名> 。                                    
========================================================================================*/
#include "RadioUart.h"

#include "Datastru.h"
#include "Datamath.h"
#include "Timer.h"
#include "AnalogDeal.h"
#include "Esp8266Deal.h"

/*=======================================================================================
下面这三条指令是用于区分编译系统为 C++ 或 C 的预处理指令。                               
"__cplusplus" 为 C++ 预处理器名字，这三条指令表明接在其下面的那些指令为 C 程序特征.      
=======================================================================================*/
#ifdef __cplusplus
extern "C" {
#endif


/*=======================================================================================
                            本源程序文件内部使用的字符化常数定义                         
=======================================================================================*/
/*---------------------------------------------------------------------------------------
的字符化常数定义：
----------------------------------------------------------------------------------------*/


/*=======================================================================================
                             本源程序文件内部使用的函数原型声明                          
=======================================================================================*/
static void RadioSendDataHandle(void);

static void RadioReadDataHandle(void);

static void RadioWaitAckOverHandle(void);

/*=======================================================================================
                       本源程序文件内部使用的局部常量、字符化常数定义                    
=======================================================================================*/
/*---------------------------------------------------------------------------------------
的局部常量、字符化常数定义：
---------------------------------------------------------------------------------------*/


/*=======================================================================================
                                         全局常量定义                                    
=======================================================================================*/
/*---------------------------------------------------------------------------------------
的全局常量定义：
---------------------------------------------------------------------------------------*/


/*=======================================================================================
                                         全局变量定义                                    
=======================================================================================*/
/*---------------------------------------------------------------------------------------
的全局变量定义：
---------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------------
无线接收任务标志的全局变量声明：
--------------------------------------------------------------------------------------*/
RadioUartBits gbitRadio;

/*--------------------------------------------------------------------------------------
无线接收的全局变量声明：
--------------------------------------------------------------------------------------*/
RadioUartStru gstvRadio;

// 串口声明
UART_HandleTypeDef huart1;

/*--------------------------------------------------------------------------------------  
 无线数据报文缓冲区队列的全局变量声明 ：  
 注：队头指针是用于处理操作索引 ，队尾指针是用于添加内容索引。  
    继电器模块缓存区存在最后面的位置  
--------------------------------------------------------------------------------------*/  
RadioDataQueue gstvRadioQue;  

uint8_t rx_data; // 接收缓冲区


/*=======================================================================================
                             本源程序文件内部使用的局部变量定义                          
=======================================================================================*/




/*
*****************************************************************************************
                            　       程序指令代码清单
*****************************************************************************************
*/




/*!
 * \fn     RadioUart_Init
 * \brief  无线通信初始化
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void RadioUart_Init(void)
{
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }
  HAL_UART_Init(&huart1);
  HAL_UART_MspInit(&huart1);

  // 使能 UART1 接收中断  
  HAL_UART_Receive_IT(&huart1, &gstvRadio.RxBuf[gstvRadio.RxCnt], 1);
}



/*!
 * \fn     HAL_UART_MspInit
 * \brief  串口IO口初始化
 *          
 * \param  [in] UART_HandleTypeDef* uartHandle   #
 * 
 * \retval void
 */
void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct;
  if(uartHandle->Instance==USART1)
  {
    /* USER CODE BEGIN USART1_MspInit 0 */

    /* USER CODE END USART1_MspInit 0 */
    /* USART1 clock enable */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART1_CLK_ENABLE();
    
    /**USART1 GPIO Configuration    
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX 
    */
    GPIO_InitStruct.Pin = GPIO_PIN_9|GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* USART1 interrupt Init */
    HAL_NVIC_SetPriority(USART1_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
    /* USER CODE BEGIN USART1_MspInit 1 */

    /* USER CODE END USART1_MspInit 1 */
  }
}

/*!
 * \fn     HAL_UART_MspDeInit
 * \brief  默认配置
 *          
 * \param  [in] UART_HandleTypeDef* uartHandle   #
 * 
 * \retval void
 */
void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{
  if(uartHandle->Instance==USART1)
  {
    /* USER CODE BEGIN USART1_MspDeInit 0 */

    /* USER CODE END USART1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART1_CLK_DISABLE();
  
    /**USART1 GPIO Configuration    
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX 
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_9|GPIO_PIN_10);

    /* USART1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART1_IRQn);
    /* USER CODE BEGIN USART1_MspDeInit 1 */

    /* USER CODE END USART1_MspDeInit 1 */
  }
} 


/*!
 * \fn     RadioUartClearSram
 * \brief  初始化
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void RadioUartClearSram(void)
{
  QueueInit(&gstvRadioQue, sizeof(RadioDataQueue), cRadioBufNum, sizeof(RadioDataStru));  
  
  MemClearSram(&gbitRadio, sizeof(RadioUartBits));  
  MemClearSram2(&gstvRadio, sizeof(RadioUartStru)); 
}

/*!
 * \fn     RadioUartManage
 * \brief  无线通信处理
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void RadioUartManage(void)
{
  RadioUartStru *pRadio;
  
  pRadio    = &gstvRadio;
  
  RadioWaitAckOverHandle();
  
  /* 串口接收数据处理 */   
  if(gbitRadio.RxByteOver  == SET)  
  {  
    if(TimerGet1msSubb(pRadio->RxByteOver, cKeypadOverByte))  
    {  
      gbitRadio.RxByteOver  = CLEAR;  
      pRadio->RxCnt = 0;
      RadioReadDataHandle();  
    }  
  }  
  
  /* 串口发送数据处理 */   
  if(TimerGet1msSubb(pRadio->RxTxTick, 200))  
  {  
    gstvRadio.RxTxTick = TimerGet1msInc();
    RadioSendDataHandle(); 
  } 
}

/*!
 * \fn     RadioSendDataHandle
 * \brief  发送数据处理。
 *          
 * \param  [in] void   #
 * 
 * \retval static void
 */
static void RadioSendDataHandle(void)
{

}


/*!
 * \fn     RadioReadDataHandle
 * \brief  接收数据处理。
 *          
 * \param  [in] void   #
 * 
 * \retval static void
 */
static void RadioReadDataHandle(void)
{

}


/*!
 * \fn     RadioWaitAckOverHandle
 * \brief  终端等待服务器应答处理
 *          
 * \param  [in] void   #
 * 
 * \retval static void
 */
static void RadioWaitAckOverHandle(void)
{

}



/*!
 * \fn     RadioDevAlarmToGw
 * \brief  配件报警数据到网关
 *          
 * \param  [in] MacAddrStru   *MacAddr        #
 * \param  [in] DevTypeEnum   DevType         #
 * \param  [in] RadioDevAlarmEnum  DevAlarm   #
 * 
 * \retval void
 */
void  RadioDevAlarmToGw(MacAddrStru   *MacAddr,    // 地址
                        DevTypeEnum   DevType,    // 配件类型
                        RadioDevAlarmEnum  DevAlarm    // 配件警情        
                      )
{
  u8  buf[cRadioRxSize];

  buf[0] = 0x00;              // 参数序号
  buf[1] = cRadioDevAlarmOpateID;   // 参数ID
  buf[2] = 0x01;              // 参数长度
  buf[3] = (u8)DevAlarm;

  buf[4] = 0x00;                              // 参数序号
  buf[5] = cRadioDevStateID;            // 参数ID
  buf[6] = 0x04;                              // 参数长度
  MemCopySramToSram(&gstvRadio.DevAlarm, &buf[7], 2);  // 参数值	
  MemCopySramToSram(&gstvRadio.DevState, &buf[9], 2);

  buf[11] = 0x00;                                                   // 参数序号
  buf[12] = cRadioDevBattVoltID;                             // 参数ID
  buf[13] = 0x01;                                                   // 参数长度
  buf[14] = gstvAnalog.BataVolt/10;   //参数值(电压值)

  buf[15] = 0x00;                                                   // 参数序号
  buf[16] = cRadioDevRSSIID;                             // 参数ID
  buf[17] = 0x01;                                                   // 参数长度
  buf[18] = gstvRadio.RssiVal;   //参数值(电压值)
 
  RadioTxDevWiteToGW(MacAddr, DevType, 20, 0x04, &buf);
}        





/*------------------------------------------------------------------------------------  
 数据〖配件写参数到网关〗  
-------------------------------------------------------------------------------------*/  
void  RadioTxDevWiteToGW(MacAddrStru   *MacAddr,    // 地址
                         DevTypeEnum   DevType,    // 配件类型
                         u8            Paralen,    // 参数总长度（包括参数总数）
                         u8            ParaSum,    // 参数总数
                         void         *pParaVal    // 参数值         
                     )
{
  RadioDataStru  buf;
  u8              *pSrc;
  
  pSrc         = pParaVal;
  MemCopySramToSram(MacAddr, &buf.MacAddr, cSysMacSize);
  
  buf.DevType  = DevType;          // 配件类型
  buf.MessType = EnRmDevWiteToGW;  // 配件写参数到网关 
  
  buf.Len     = Paralen;              // 数据长度
  buf.Data[0] = ParaSum;              // 参数总数
  MemCopySramToSram(pSrc, &buf.Data[1], Paralen-1);
  
  QueueInsert(&gstvRadioQue, &buf, sizeof(RadioDataStru));
}   

/*!
 * \fn     RadioDealClearRxBuf
 * \brief  清除接受缓存数据
 *          
 * \param  [in] UART_HandleTypeDef *huart   #
 * 
 * \retval void
 */
void RadioDealClearRxBuf(void)
{
  memset(&gstvRadio.RxBuf[0], 0, cRadioRxSize);
  gstvRadio.RxCnt = 0;
}


/*!
 * \fn     HAL_UART_RxCpltCallback
 * \brief  UART1 接收回调函数
 *          
 * \param  [in] UART_HandleTypeDef *huart   #
 * 
 * \retval void
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)  
{  
  if(huart->Instance == USART1)  
  {  
    #if 0
    gstvRadio.RxBuf[gstvRadio.RxCnt] = (uint8_t)(huart->Instance->RDR);
    gbitRadio.RxByteOver    = SET;  
    gstvRadio.RxByteOver    = TimerGet1msInc();   // 接收数据两具字节不能超时 5ms  
    
    gstvRadio.RxCnt++;  
    if(gstvRadio.RxCnt == cRadioRxSize)  
    {  
      gstvRadio.RxCnt--;  
    } 
    
    // 重新使能接收中断  
    HAL_UART_Receive_IT(&huart1, &gstvRadio.RxBuf[gstvRadio.RxCnt], 1); 
    #endif

    //HAL_UART_Transmit(&huart1, &rx_data, 1, HAL_MAX_DELAY); // 回传接收到的数据
    rx_data = (uint8_t)(huart->Instance->RDR);
    Esp8266_Rx_IRQHandle(rx_data);
    
    HAL_UART_Receive_IT(&huart1, &rx_data, 1); // 再次开启中断接收
  }  
} 




/*=======================================================================================
下面这三条指令是用于与上面三条区分编译系统为 C++ 或 C 的预处理指令相对应。用于指定
 extern "C" 链接指示符作用域，此处的"}"与上面的"{"相对应，为链接指示符作用结束符。
=======================================================================================*/
#ifdef __cplusplus
}
#endif


/*
*****************************************************************************************
                                 本Ｃ语言源程序文件到此结束
*****************************************************************************************
*/
