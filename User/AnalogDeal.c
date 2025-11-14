/*!
 ***************************************************************************************
 *
 *  Copyright ? 2017-2018 yifneg. All Rights Reserved.
 *
 * \file      AnalogDeal.c
 * \author    yifeng
 * \version   1.0
 * \date      2024年5月16日
 * \brief     电压采集处理源程序
 *
 *--------------------------------------------------------------------------------------
 * \attention
 *
 *
 ***************************************************************************************
 */

/*****************************************************************************************
 change history: 
    1.date  : 2024年5月16日
      author: yifeng
      change: create file

*****************************************************************************************/


/*========================================================================================
                                 本源程序包括的头文件                                     
建议：包含本项目的文件使用 #include "文件名.扩展名"，                                   
      包含系统库的文件使用 #include <文件名.扩展名> 。                                    
========================================================================================*/
#include "AnalogDeal.h"
#include "Datamath.h"
#include "RadioUart.h"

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
AnalogDealStru gstvAnalog;


ADC_HandleTypeDef hadc1;


/*=======================================================================================
                             本源程序文件内部使用的局部变量定义                          
=======================================================================================*/




/*
*****************************************************************************************
                            　       程序指令代码清单
*****************************************************************************************
*/







/*!
 * \fn     AnalogDealBattHandle
 * \brief  ADC检测函数
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void AnalogDealBattHandle(void)
{
  uint32_t  Calibration=0;
  uint32_t  ADVal = 0;
  uint8_t   i;
  uint16_t  ADMax;
  uint16_t  ADMin;
  uint16_t  temp = 0x00;  
  uint16_t  BataVolt; 
  
  ADC_ChannelConfTypeDef sConfig;

  hadc1.Instance                   = ADC1;
  hadc1.Init.ClockPrescaler        = ADC_CLOCK_ASYNC_DIV1;
  hadc1.Init.Resolution            = ADC_RESOLUTION_12B;
  hadc1.Init.DataAlign             = ADC_DATAALIGN_RIGHT;
  hadc1.Init.ScanConvMode          = ADC_SCAN_DISABLE;
  hadc1.Init.EOCSelection          = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait      = DISABLE;
  hadc1.Init.ContinuousConvMode    = DISABLE;
  hadc1.Init.NbrOfConversion       = 1;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv      = ADC_SOFTWARE_START;
  hadc1.Init.ExternalTrigConvEdge  = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.Overrun               = ADC_OVR_DATA_PRESERVED;
  hadc1.Init.OversamplingMode      = DISABLE;
  if(HAL_ADC_Init(&hadc1) != HAL_OK)
  {
  }
  HAL_ADC_MspInit(&hadc1);
  sConfig.Channel      = ADC_CHANNEL_11;
  sConfig.Rank         = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_12CYCLES_5;
  sConfig.SingleDiff   = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  if(HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
  }

  //启动ADC校验功能
  HAL_ADCEx_Calibration_Start(&hadc1,ADC_SINGLE_ENDED);

  // 获取校准值
  Calibration = HAL_ADCEx_Calibration_GetValue(&hadc1, ADC_SINGLE_ENDED);
  //printf("Calibration=%4d\r\n",Calibration);

  for(i = 0; i < cAnalogSamplesCnt; i++)
  {
    // 启动转换
    HAL_ADC_Start(&hadc1);
    
    // 等待转换结束
    HAL_ADC_PollForConversion(&hadc1, 20);// 超时20ms
    
    // 读取结果
    gstvAnalog.ADBuffer[i] = HAL_ADC_GetValue(&hadc1);
  }


  /* 算术平均法式 */  
  ADMax = ADMin = gstvAnalog.ADBuffer[1];
  for(i=1; i<cAnalogSamplesCnt; i++)  
  {  
    temp += gstvAnalog.ADBuffer[i] & 0x0fff;  
    if(ADMin > gstvAnalog.ADBuffer[i]) 
    {
      ADMin = gstvAnalog.ADBuffer[i];
    }
    if(ADMax < gstvAnalog.ADBuffer[i]) 
    {
      ADMax = gstvAnalog.ADBuffer[i];
    }
  }  
  temp -= ADMin + ADMax;
  ADVal = (u16)(temp/(cAnalogSamplesCnt-3));  


  //printf("ADVal=%4d\r\n", ADVal);
  
  gstvAnalog.ADValue  = ADVal;
  gstvAnalog.BataVolt = ((u32)gstvAnalog.ADValue)*330/4096 ;


  if(gstvAnalog.PowerOn != 0x00)
  {
    if(BataVolt < 350)   //低电(电池电压小于3.5V)
    {
      gstvRadio.DevState.Batt = SET;
    }
    else if(BataVolt > 370)    //低电恢复(电池电压大于3.7V)
    {
      gstvRadio.DevState.Batt = CLEAR;
    }
    else
    {
    }
    gstvAnalog.PowerOn = 0;
  }
  else
  {
    if(gstvAnalog.BattRst == 0)
    {
      if(BataVolt < 350)   //低电(电池电压小于3.5V)
      {
        gstvRadio.DevState.Batt = SET;
        if(gstvAnalog.BattRst == CLEAR)
        {
          RadioDevAlarmToGw(&gstvRadio.DevMac, EnDtOutdoorSiren, EnDaDevBattLow);
        }
        gstvAnalog.BattRst = SET;
      }
    } 
    else 
    {
      if(BataVolt > 370)    //低电恢复(电池电压大于3.7V)
      {
        gstvRadio.DevState.Batt = CLEAR;
        if(gstvAnalog.BattRst == SET)
        {
          RadioDevAlarmToGw(&gstvRadio.DevMac, EnDtOutdoorSiren, EnDaDevBattLowRst);
        }
        gstvAnalog.BattRst = CLEAR;
      }
    }
  }
}



/*!
 * \fn     HAL_ADC_MspInit
 * \brief  引脚初始化
 *          
 * \param  [in] ADC_HandleTypeDef* adcHandle   #
 * 
 * \retval void
 */
void HAL_ADC_MspInit(ADC_HandleTypeDef* adcHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct;
  if(adcHandle->Instance==ADC1)
  {
    /* USER CODE BEGIN ADC1_MspInit 0 */
 
    /* USER CODE END ADC1_MspInit 0 */
    /* ADC1 clock enable */
    __HAL_RCC_ADC_CLK_ENABLE();
  
    /**ADC1 GPIO Configuration    
    PA6     ------> ADC1_IN11
    */
    GPIO_InitStruct.Pin = GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG_ADC_CONTROL;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* USER CODE BEGIN ADC1_MspInit 1 */
  
    /* USER CODE END ADC1_MspInit 1 */
  }
}

/*!
 * \fn     HAL_ADC_MspDeInit
 * \brief  默认配置
 *          
 * \param  [in] ADC_HandleTypeDef* adcHandle   #
 * 
 * \retval void
 */
void HAL_ADC_MspDeInit(ADC_HandleTypeDef* adcHandle)
{

  if(adcHandle->Instance==ADC1)
  {
    /* USER CODE BEGIN ADC1_MspDeInit 0 */
  
    /* USER CODE END ADC1_MspDeInit 0 */
      /* Peripheral clock disable */
      __HAL_RCC_ADC_CLK_DISABLE();
    
      /**ADC1 GPIO Configuration    
      PA1     ------> ADC1_IN6
      PA2     ------> ADC1_IN7
      PA3     ------> ADC1_IN8 
      */
      HAL_GPIO_DeInit(GPIOA, GPIO_PIN_6);
  
    /* USER CODE BEGIN ADC1_MspDeInit 1 */
  
    /* USER CODE END ADC1_MspDeInit 1 */
  }
} 



/*!
 * \fn     AnalogDealCleanSram
 * \brief  清除内存
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void AnalogDealCleanSram(void)
{
  MemClearSram(&gstvAnalog, sizeof(AnalogDealStru));
}



/*!
 * \fn     AnalogDealBattDetTake
 * \brief  电压检测
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void AnalogDealBattDetTake(void)
{
   AnalogDealStru  *pAnalog;  
   
   pAnalog  = &gstvAnalog;  

   pAnalog->BattDetDelay++;
   if(pAnalog->BattDetDelay >= cSys10minTick)
   {
     pAnalog->BattDetDelay = 0;

     AnalogDealBattHandle();

     AnalogDealEnterLowPowerMode();
   }
}


/*!
 * \fn     AnalogDealEnterLowPowerMode
 * \brief  低功耗模式
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void AnalogDealEnterLowPowerMode(void)
{
   __HAL_RCC_ADC_CLK_DISABLE();

   GPIO_InitTypeDef GPIO_InitStruct;

   GPIO_InitStruct.Pin = GPIO_PIN_6;
   GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
   GPIO_InitStruct.Pull = GPIO_NOPULL;
   HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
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






