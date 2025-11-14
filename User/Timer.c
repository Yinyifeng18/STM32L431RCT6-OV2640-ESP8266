/*!
 ***************************************************************************************
 *
 *  Copyright ? 2017-2018 yifneg. All Rights Reserved.
 *
 * \file      Timer.c
 * \author    yifeng
 * \version   1.0
 * \date      2024年5月7日
 * \brief     定时器源程序
 *
 *--------------------------------------------------------------------------------------
 * \attention
 *
 *
 ***************************************************************************************
 */

/*****************************************************************************************
 change history: 
    1.date  : 2024年5月7日
      author: yifeng
      change: create file

*****************************************************************************************/


/*========================================================================================
                                 本源程序包括的头文件                                     
建议：包含本项目的文件使用 #include "文件名.扩展名"，                                   
      包含系统库的文件使用 #include <文件名.扩展名> 。                                    
========================================================================================*/
#include "Timer.h"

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
/*--------------------------------------------------------------------------------------
计时器的全局变量定义： 
--------------------------------------------------------------------------------------*/
TimerIncStru  gstvTimerInc;
/*--------------------------------------------------------------------------------------
定时器的全局变量定义：
--------------------------------------------------------------------------------------*/
TimerCntStru  gstvTimerCnt;


TIM_HandleTypeDef htim2;


/*=======================================================================================
                             本源程序文件内部使用的局部变量定义                          
=======================================================================================*/




/*
*****************************************************************************************
                            　       程序指令代码清单
*****************************************************************************************
*/




/*!
 * \fn     TimerInit
 * \brief  定时器的初始化。
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
/* TIM2 init function */
void MX_TIM2_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig;
  TIM_MasterConfigTypeDef sMasterConfig;

  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 240;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 100;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }
  // 驱动定时器，并使能中断
	 HAL_TIM_Base_Start_IT(&htim2);
}


void MX_TIM2_Start(void)
{
  HAL_TIM_Base_Start_IT(&htim2);
}

void MX_TIM2_Stop(void)
{
  HAL_TIM_Base_Stop_IT(&htim2);
}


void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM2)
  {
  /* USER CODE BEGIN TIM2_MspInit 0 */

  /* USER CODE END TIM2_MspInit 0 */
    /* TIM2 clock enable */
    __HAL_RCC_TIM2_CLK_ENABLE();

    /* TIM2 interrupt Init */
    HAL_NVIC_SetPriority(TIM2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);
  /* USER CODE BEGIN TIM2_MspInit 1 */

  /* USER CODE END TIM2_MspInit 1 */
  }
}

void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* tim_baseHandle)
{

  if(tim_baseHandle->Instance==TIM2)
  {
  /* USER CODE BEGIN TIM2_MspDeInit 0 */

  /* USER CODE END TIM2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_TIM2_CLK_DISABLE();

    /* TIM2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(TIM2_IRQn);
  /* USER CODE BEGIN TIM2_MspDeInit 1 */

  /* USER CODE END TIM2_MspDeInit 1 */
  }
} 


/*!
 * \fn     HAL_TIM_PeriodElapsedCallback
 * \brief  定时器更新中断回调函数
 *          
 * \param  [in] TIM_HandleTypeDef *htim   #
 * 
 * \retval void
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
//  HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_12);
  TimerUpdataIsr();
}



/*!
 * \fn     TimerGet1msInc
 * \brief      读取1ms计时器数值。
 *          
 * \param  [in] void   #
 * 
 * \retval u16
 */
unsigned short TimerGet1msInc(void)
{
  return (gstvTimerInc.Inc1msCnt);
}

/*!
 * \fn     TimerGet1sInc
 * \brief      读取1s计时器数值。
 *          
 * \param  [in] void   #
 * 
 * \retval u16
 */
unsigned short TimerGet1sInc(void)
{
  return (gstvTimerInc.Inc1sCnt);
}


/*!
 * \fn     TimerGet1minInc
 * \brief  读取1min计时器数值。
 *          
 * \param  [in] void   #
 * 
 * \retval u16
 */
unsigned short TimerGet1minInc(void)
{
  return(gstvTimerInc.Inc1minCnt);
}


/*!
 * \fn     TimerGet1msSubb
 * \brief      计算与1ms计时器差值
 *          
 * \param  [in] u16 MsCnt     #
 * \param  [in] u16 SubbVal   #
 * 
 * \retval bool
 */
bool TimerGet1msSubb(unsigned short MsCnt, unsigned short SubbVal)
{
  unsigned short Count;
  unsigned short Value;
  unsigned short Subb;
 
  Count  = MsCnt;
  Value  = SubbVal;
  Subb   = gstvTimerInc.Inc1msCnt - Count;
  if(Subb >= Value)
  {
    return(TRUE);
  }
  else
  {
    return(FALSE);
  }
}




/*!
 * \fn     TimerGet1sSubb
 * \brief      计算与1s计时器差值。
 *          
 * \param  [in] u16 SecCnt    #
 * \param  [in] u16 SubbVal   #
 * 
 * \retval bool
 */
bool TimerGet1sSubb(unsigned short SecCnt, unsigned short SubbVal)
{
  unsigned short Count;
  unsigned short Value;
  unsigned short Subb;
  
  Count  = SecCnt;
  Value  = SubbVal;
  Subb   = gstvTimerInc.Inc1sCnt - Count;
  if(Subb >= Value)
  {
    return(TRUE);
  }
  else
  {
    return(FALSE);
  }
}


/*!
 * \fn     TimerGet1minSubb
 * \brief      计算与1min计时器差值。
 *          
 * \param  [in] u16 MinCnt    #
 * \param  [in] u16 SubbVal   #
 * 
 * \retval bool
 */
bool TimerGet1minSubb(unsigned short MinCnt, unsigned short SubbVal)
{
  unsigned short Count;
  unsigned short Value;
  unsigned short Subb;
 
  Count  = MinCnt;
  Value  = SubbVal;
  Subb   = gstvTimerInc.Inc1minCnt - Count;
  
  if(Subb >= Value)
  {
    return(TRUE);
  }
  else
  {
    return(FALSE);
  }
}

/*!
 * \fn     TimerUpdataIsr
 * \brief  中断程序
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void TimerUpdataIsr(void)
{
  gstvTimerInc.Inc1msCnt++;
  gstvTimerCnt.Timing1sCnt++;

  HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_4);
  if(gstvTimerCnt.Timing1sCnt >= 1000)
  {
    
    gstvTimerCnt.Timing1sCnt = 0;
    gstvTimerInc.Inc1sCnt++;
    gstvTimerCnt.Timing1minCnt++;
    
    if(gstvTimerCnt.Timing1minCnt >= 60)
    {
      gstvTimerCnt.Timing1minCnt = 0;
      gstvTimerInc.Inc1minCnt++;
    }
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



