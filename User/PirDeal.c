/*!
 ***************************************************************************************
 *
 *  Copyright ? 2017-2018 yifneg. All Rights Reserved.
 *
 * \file      PirDeal.c
 * \author    yifeng
 * \version   1.0
 * \date      2024年5月21日
 * \brief     PIR处理源程序
 *
 *--------------------------------------------------------------------------------------
 * \attention
 *
 *
 ***************************************************************************************
 */

/*****************************************************************************************
 change history: 
    1.date  : 2024年5月21日
      author: yifeng
      change: create file

*****************************************************************************************/


/*========================================================================================
                                 本源程序包括的头文件                                     
建议：包含本项目的文件使用 #include "文件名.扩展名"，                                   
      包含系统库的文件使用 #include <文件名.扩展名> 。                                    
========================================================================================*/
#include "PirDeal.h"

#include "Timer.h"
#include "EepromDeal.h"
#include "Datamath.h"
#include "OV2640Deal.h"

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
static void PirDealClearSram(void);
static int PirDealReadPir(void);
static void PirDetHandle(void);
static void PirResultOutputHandle(void);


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
PirDealBits  gbitPir;
PirDealStru  gstvPir;


/*=======================================================================================
                             本源程序文件内部使用的局部变量定义                          
=======================================================================================*/




/*
*****************************************************************************************
                            　       程序指令代码清单
*****************************************************************************************
*/



/*!
 * \fn     PirDeal_Init
 * \brief  PIR初始化
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void PirDeal_Init(unsigned char mode)
{
  GPIO_InitTypeDef GPIO_InitStruct;

  __HAL_RCC_GPIOA_CLK_ENABLE();

  GPIO_InitStruct.Pin = cPir1Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(cPir1Port, &GPIO_InitStruct);
 
  GPIO_InitStruct.Pin = cPir2Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(cPir2Port, &GPIO_InitStruct);


  if(mode == 0)
  {
    PirDealClearSram();
    // 等待60秒
    gstvPir.Delay = TimerGet1sInc();
    gstvPir.State = 4; 
    gbitPir.PowerLockFlg = SET;
  }
}



/*!
 * \fn     PirDealClearSram
 * \brief  清除内存
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
static void PirDealClearSram(void)
{
  MemClearSram(&gbitPir, sizeof(PirDealBits));
  MemClearSram(&gstvPir, sizeof(PirDealStru));
}


/*!
 * \fn     PirDealReadPir
 * \brief  读引脚状态
 *          
 * \param  [in] void   #
 * 
 * \retval unsigned char
 */
static int PirDealReadPir(void)
{
  if(cPir1Read() == 1 && cPir2Read() == 0)
  {
    return 1;
  }
  else if(cPir1Read() == 0 && cPir2Read() == 1) 
  {
    return 2;
  }
    
  return 0;
}



/*!
 * \fn     PirDealManage
 * \brief  PIR管理
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void PirDealManage(void)
{
  PirDetHandle();

  PirResultOutputHandle();

  PirDealLockHandle(0x01);
}



/*!
 * \fn     PirDetHandle
 * \brief  检测处理
 *          
 * \param  [in] void   #
 * 
 * \retval static void
 */
static void PirDetHandle(void)
{
  static int PirDet1, PirDet2, PirDet3;
  PirDealStru  *pPir;

  pPir = &gstvPir;
  
  switch(pPir->State)
  {
    case 0:  // 等待一个边沿
    {
      if(gbitPir.LockFlg == CLEAR)
      {
        PirDet1 = PirDealReadPir();
        if(PirDet1 > 0)
        {
          pPir->Delay = TimerGet1msInc();
          pPir->State = 1;
          pPir->ErrCnt = 0;
          //printf("Pir State: %d, %d\n", pPir->State, PirDet1);
        }
      }
      break;
    }
    case 1: // 检查一沿是否有效（大于48ms）
    {
      if((TimerGet1msSubb(pPir->Delay, 200) == 1 && gstvEeSys.PirPulse == 0)
      || (TimerGet1msSubb(pPir->Delay, 160) == 1 && gstvEeSys.PirPulse == 1))
      {
        pPir->Delay = TimerGet1msInc();

        if(gstvEeSys.PirPulse == 0)  // 单边沿模式
        {
          if(!gbitPir.LockFlg)   //当前未封锁
          {
            gbitPir.InitFlg = SET;
            pPir->AlarmDelay100ms = TimerGet1msInc();
            
            gbitPir.LockFlg = SET;
            //printf("gbitPir.InitFlg: 1\n");
            pPir->Delay_10s = 0;
          }
          else if(gstvEeSys.PirMode == 1)  // 当前已封锁，且处于连续模式
          {
            pPir->Delay_10s = 0;
          }
          pPir->State = 0;
        }
        else  // 双边沿模式
        {
          pPir->State = 2;  // 进入另一个沿检测
        }
      }
      else 
      {
        if(TimerGet1msSubb(pPir->Delay2ms, 2))
        {
          pPir->Delay2ms = TimerGet1msInc();
          PirDet3 = PirDealReadPir();
          //printf("Pir State: %d  %d\n", PirDet1, PirDet3);
          if(PirDet3 != PirDet1)
          {
            //printf("Pir State: %d\n", PirDet3);
            pPir->ErrCnt++;
            if(pPir->ErrCnt >= 3)
            {
              pPir->ErrCnt = 0;
              pPir->State = 0;   //  信号未保持 检测无效
              //printf("pPir->State = 0 255\n");
            }
          }
          else
          {
            pPir->ErrCnt = 0;
          }
        }
      }
      break;
    }
    case 2:  // 当前为双边沿模式，需要再等一个边沿
    {
      if(TimerGet1msSubb(pPir->Delay, 2500) == 1)  // 超时时间到
      {
        pPir->State = 0;   //  超时 检测无效
      }
      else
      {
        PirDet2 = PirDealReadPir();
        if((PirDet1 == 1 && PirDet2 == 2)
        || (PirDet1 == 2 && PirDet2 == 1)) 
        {
          // 检测到相反的信号
          pPir->Delay = TimerGet1msInc();
          pPir->State = 3;
        }
      }
      break;
    }
    case 3:  // 当前为双边沿模式，已经检测到了第二沿，需要检查边沿是否有效（大于48ms）
    {
      if(TimerGet1msSubb(pPir->Delay, 120) == 1)
      { 
        //检测到有效沿
        pPir->Delay = TimerGet1msInc();
        if (!gbitPir.LockFlg)      //当前未封锁
        { 
          gbitPir.InitFlg = SET; // 输出信号
          pPir->AlarmDelay100ms = TimerGet1msInc();
          //printf("gbitPir.InitFlg: 2\n");
          
          gbitPir.LockFlg = SET;
          pPir->Delay_10s = 0; // 启动10s计时器
        } 
        else if (gstvEeSys.PirMode == 1)  // 当前已封锁，且处于连续模式
        {
          pPir->Delay_10s = 0; // 重置10s计时器
        }
        pPir->State = 0;
      }
      else if(PirDealReadPir() != PirDet2) 
      {
        pPir->State = 0;   // 信号未保持 检测无效
      }
      break;
    }
    case 4:  // 初始化阶段
    {
      
      break;
    }
    default:
    {
      break;
    }
  }
}


/*!
 * \fn     PirDealLockHandle
 * \brief  封锁处理
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void PirDealLockHandle(unsigned char mode)
{
  PirDealStru  *pPir;
  
  pPir = &gstvPir;

  if(mode == 0)
  {
    // 上电封锁60秒
    if(gbitPir.PowerLockFlg == SET)
    {
      pPir->Delay++;
      if(pPir->Delay >= cPirInitTime) 
      {
        gbitPir.PowerLockFlg  = CLEAR;
        //初始化封锁
        gbitPir.StartFlg = SET;
        pPir->State = 0; //开始检测
  
        pPir->Delay = 0;
        //printf("PowerLockFlg OK\n");
      } 
    }
  
    if(gbitPir.LockFlg == SET)
    {
      pPir->Delay_10s++;
      if(pPir->Delay_10s >= cPirLockTime)
      {
        // 封锁时间到
        pPir->Delay_10s = 0;
        gbitPir.LockFlg = CLEAR;
        pPir->State = 0;
  
        //printf("10s Lock End\n");
      }
    }
  }
  else
  {
    if(TimerGet1msSubb(gstvPir.Delay_1s, 1000))
    {
      gstvPir.Delay_1s = TimerGet1msInc();
      
      // 上电封锁60秒
      if(gbitPir.PowerLockFlg == SET)
      {
        pPir->Delay++;
        if(pPir->Delay >= cPirInitTime) 
        {
          gbitPir.PowerLockFlg  = CLEAR;
          //初始化封锁
          gbitPir.StartFlg = SET;
          pPir->State = 0; //开始检测
    
          pPir->Delay = 0;
          //printf("PowerLockFlg OK\n");
        } 
      }
    
      if(gbitPir.LockFlg == SET)
      {
        pPir->Delay_10s++;
        if(pPir->Delay_10s >= cPirLockTime)
        {
          // 封锁时间到
          pPir->Delay_10s = 0;
          gbitPir.LockFlg = CLEAR;
          pPir->State = 0;
    
          //printf("10s Lock End\n");
        }
      }
    }
  }

}

/*!
 * \fn     PirResultOutputHandle
 * \brief  结果处理
 *          
 * \param  [in] void   #
 * 
 * \retval static void
 */
static void PirResultOutputHandle(void)
{
  PirDealStru  *pPir;

  pPir = &gstvPir;

  if(TimerGet1msSubb(pPir->AlarmDelay100ms, 100) == 1)
  {
    pPir->AlarmDelay100ms = TimerGet1msInc();

    if(gbitPir.StartFlg == SET)  // 已经初始化完成，
    {
      if(gbitPir.InitFlg == SET)
      {
        gbitPir.InitFlg = RESET;
        /* 检测到有人，发送警情给网关 */
        //printf("pir ok\n");

        Ov2640StartRunTask();
      }
    }
    else
    {
      // 等待初始化完成，预热时间60秒
      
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




