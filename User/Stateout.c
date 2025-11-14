/*!
 ***************************************************************************************
 *
 *  Copyright ? 2017-2018 yifneg. All Rights Reserved.
 *
 * \file      Stateout.c
 * \author    yifeng
 * \version   1.0
 * \date      2024年5月16日
 * \brief     输入输出源程序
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
#include "Stateout.h"
#include "Datamath.h"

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
static void StateTamperDetTask(void);
static void StateWakeUpMcuHandle(void);
static void StateOnlineDetHandle(void);
static void StateNetworkDetHandle(void);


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
StateoutBits  gbitState;
StateoutStru  gstvState;


/*=======================================================================================
                             本源程序文件内部使用的局部变量定义                          
=======================================================================================*/




/*
*****************************************************************************************
                            　       程序指令代码清单
*****************************************************************************************
*/


/*!
 * \fn     StateOut_Init
 * \brief  输入输出端口初始化
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void StateOut_Init(unsigned char mode)
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  
  GPIO_InitTypeDef GPIO_InitStruct;

  // 防拆
  GPIO_InitStruct.Pin = cStateTamperPin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(cStateTamperPort, &GPIO_InitStruct);

  // 唤醒MCU
  GPIO_InitStruct.Pin = cStateWakeUpMcuPin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(cStateWakeUpMcuPort, &GPIO_InitStruct);

  // 唤醒无线模块
  GPIO_InitStruct.Pin = cStateWakeUpModPin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(cStateWakeUpModePort, &GPIO_InitStruct);
  
  // OV2640电源控制
  GPIO_InitStruct.Pin = cStateOVPowerPin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(cStateOVPowerPort, &GPIO_InitStruct);
  StateCloseOv2640Power();

  // 加网
  GPIO_InitStruct.Pin = cStateAddNetPin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(cStateAddNetPort, &GPIO_InitStruct);

  // 在线离线
  GPIO_InitStruct.Pin = cStateOnlinePin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(cStateOnlinePort, &GPIO_InitStruct);

  // 忙BUSY
  GPIO_InitStruct.Pin = cStateRadioBusyPin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(cStateRadioBusyPort, &GPIO_InitStruct);

  // red led
  GPIO_InitStruct.Pin = cStateRedLedPin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(cStateRedLedPort, &GPIO_InitStruct);
  HAL_GPIO_WritePin(cStateRedLedPort, cStateRedLedPin, GPIO_PIN_SET);

  if(mode == 0)
  {
    MemClearSram(&gbitState, sizeof(StateoutBits));
    MemClearSram(&gstvState, sizeof(StateoutStru));
  }
}


/*!
 * \fn     StateOutManage
 * \brief  IO管理
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void StateOutManage(void)
{
  StateTamperDetTask();
//  StateWakeUpMcuHandle();
//  StateOnlineDetHandle();
//  StateNetworkDetHandle();
}







/*!
 * \fn     StateTamperDetTask
 * \brief  防拆检测
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
static void StateTamperDetTask(void)
{
  u8  i;
  
  if(gbitState.TamperRstFlg == 0)
  {
    if(HAL_GPIO_ReadPin(cStateTamperPort, cStateTamperPin) != 0x00)
    {
      return;
    }
    else // 闭合
    {
      for(i=0; i<10; i++)
      {
        if(HAL_GPIO_ReadPin(cStateTamperPort, cStateTamperPin) != 0x00) // 闭合
        {
          break;
        }
        delay_ms(10);
      }
      if(i>=10)
      {
        gbitState.TamperRstFlg     = SET;   // 闭合

//        gstvRadio.DevState.Tamper = RESET; 

        //printf("Tamper Alarm Rst\n");
      }
    }
  }
  else
  {
    if(HAL_GPIO_ReadPin(cStateTamperPort, cStateTamperPin) == 0x00) // 闭合
    {
      return;
    }
    else // 闭合
    {
      for(i=0; i<10; i++)
      {
        if(HAL_GPIO_ReadPin(cStateTamperPort, cStateTamperPin) == 0x00)
        {
          break;
        }
        delay_ms(10);
      }
      if(i>=10)
      {
//        gstvRadio.DevState.Tamper = SET; 
//        
//        if(gbitState.TamperRstFlg == SET)
//        {
//          RadioDevAlarmToGw(&gstvRadio.DevMac, EnDtOutdoorSiren, EnDaDevTamperAlarm);
//        }
        //printf("Tamper Alarm\n");
        gbitState.TamperRstFlg = RESET; // 断开
      }
    }
  }
}


/*!
 * \fn     StateWakeUpMcuHandle
 * \brief  模块唤醒MCU
 *          
 * \param  [in] void   #
 * 
 * \retval static void
 */
static void StateWakeUpMcuHandle(void)
{
  u8  i;
  
  if(gbitState.WakeUpMcuRst == CLEAR)
  {
    for(i=0; i<100; i++)
    {
      if(HAL_GPIO_ReadPin(cStateWakeUpMcuPort, cStateWakeUpMcuPin) == RESET)
      {
        break;
      }
    }
    if(i>=100)
    {
      gbitState.WakeUpMcuRst = SET;
    }
  }
  else
  {
    for(i=0; i<100; i++)
    {
      if(HAL_GPIO_ReadPin(cStateWakeUpMcuPort, cStateWakeUpMcuPin) != RESET)
      {
        break;
      }
    }
    if(i>=100)
    {
      if(gbitState.WakeUpMcuRst == SET)
      {
        // 开始接收模块发过来的数据
        // RadioUartRxOn();

        
      }
      gbitState.WakeUpMcuRst = CLEAR;
    }
  }
}




/*!
 * \fn     StateOnlineDetHandle
 * \brief  在线检测
 *          
 * \param  [in] void   #
 * 
 * \retval static void
 */
static void StateOnlineDetHandle(void)
{
  if(HAL_GPIO_ReadPin(cStateOnlinePort, cStateOnlinePin) != RESET)
  {
    gstvState.OnlineHighCnt++;
    gstvState.OnlineLowCnt = 0x00;
  }
  else
  {
    gstvState.OnlineLowCnt++;
    gstvState.OnlineHighCnt = 0x00;
  }
  
  if(gstvState.OnlineLowCnt > 200)
  {
    gstvState.OnlineLowCnt = 0;
     
    gbitState.OnlineRst = SET;
  }
  else if(gstvState.OnlineHighCnt > 200)
  {
    gstvState.OnlineHighCnt =0;
    gbitState.OnlineRst = CLEAR;
  }
  else
  {
  }
}



/*!
 * \fn     StateNetworkDetHandle
 * \brief  网络检测
 *          
 * \param  [in] void   #
 * 
 * \retval static void
 */
static void StateNetworkDetHandle(void)
{
  if(HAL_GPIO_ReadPin(cStateAddNetPort, cStateAddNetPin) != RESET)
  {
    gstvState.NetworkHighCnt++;
    gstvState.NetworkLowCnt = 0x00;
  }
  else
  {
    gstvState.NetworkLowCnt++;
    gstvState.NetworkHighCnt = 0x00;
  }
  
  if(gstvState.NetworkLowCnt > 50)
  {
    gstvState.NetworkLowCnt = 0;
    
    gbitState.NetworkRst = SET;
  }
  else if(gstvState.NetworkHighCnt > 200)
  {
    gstvState.NetworkHighCnt =0;
    
    
    if(gbitState.NetworkRst == SET)
    {
      /* 加网成功，恢复出厂，发送一次心跳 */
      //EeResetEepromData();
      //EeReadEepromSramToSram();
      
      //gbitRadio.WaitTxHeart = SET;
      //gstvRadio.WaitTxHeartDelay = 0;
      
    }
    gbitState.NetworkRst = CLEAR;
  }
  else
  {
  }
}



/*!
 * \fn     StateOpenRadioModule
 * \brief  打开无线模块
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void StateOpenRadioModule(void)
{
  HAL_GPIO_WritePin(cStateWakeUpModePort, cStateWakeUpModPin, GPIO_PIN_RESET);
}


/*!
 * \fn     StateCloseRadioModule
 * \brief  关闭无线模块
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void StateCloseRadioModule(void)
{
  HAL_GPIO_WritePin(cStateWakeUpModePort, cStateWakeUpModPin, GPIO_PIN_SET);
}


/*!
 * \fn     StateOpenOv2640Power
 * \brief  OV2640电源控制
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void StateOpenOv2640Power(void)
{
  HAL_GPIO_WritePin(cStateOVPowerPort, cStateOVPowerPin, GPIO_PIN_RESET);
}


void StateCloseOv2640Power(void)
{
  __HAL_RCC_GPIOB_CLK_ENABLE();
  GPIO_InitTypeDef GPIO_InitStruct;
  
  GPIO_InitStruct.Pin = cStateOVPowerPin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(cStateOVPowerPort, &GPIO_InitStruct);
   
  HAL_GPIO_WritePin(cStateOVPowerPort, cStateOVPowerPin, GPIO_PIN_SET);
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





