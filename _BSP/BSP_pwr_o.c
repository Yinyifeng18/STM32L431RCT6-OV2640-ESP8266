/*******************************************************************************
* @file    BSP_pwr.c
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
*******************************************************************************/


/* Define to prevent recursive inclusion -------------------------------------*/


/* Includes ------------------------------------------------------------------*/
#include "BSP_pwr.h"

void Lp_L4Gpio(void);

/****************************************************************************
* 名    称： void LowPower_Config(void)
* 功    能： 低功耗初始化
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void LowPower_Config(void)
{
	__HAL_RCC_PWR_CLK_ENABLE();
	
#ifdef __rtc_H	
	// 低功耗模式下RTC 允许访问 ，RTC唤醒需要
	HAL_PWR_EnableBkUpAccess();
	// 禁止唤醒时钟计数
	HAL_RTCEx_DeactivateWakeUpTimer(&hrtc);
#else
	// 修改RTC时钟时钟源
	RCC_PeriphCLKInitTypeDef PeriphClkInit;
	PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_RTC;
	PeriphClkInit.RTCClockSelection = RCC_RTCCLKSOURCE_NONE;
	if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
	{
		_Error_Handler(__FILE__, __LINE__);
	}
	
	__HAL_RCC_RTC_DISABLE();		// 先暂停备份区域内的RTC时钟
	__HAL_RCC_RTCAPB_CLK_DISABLE();	// 再暂停APB总线上的RTC时钟
	HAL_PWR_DisableBkUpAccess();	// 最后才暂停整个备份区域的时钟
#endif
	
	
	
	// 禁止 PVD
	HAL_PWR_DisablePVD();
	
	// 禁用Flash预存取，降低性能，降低功耗
	__HAL_FLASH_PREFETCH_BUFFER_DISABLE();
	
	// 关闭VREFINT	少3uA
	// HAL_PWREx_EnableUltraLowPower();
	// 忽略VREFINT 加快启动速度
	// HAL_PWREx_EnableFastWakeUp();
	
	// 唤醒后选择哪个启动时钟源
	__HAL_RCC_WAKEUPSTOP_CLK_CONFIG(RCC_STOP_WAKEUPCLOCK_MSI);
	
	// 降低核心工作电压，需要根据实际工作频率设置，建议在Cubemx内的RCC项目中配置
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);
	
	
}




/****************************************************************************
* 名    称：
* 功    能： 进入STOP模式
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void LowPower_enter_stop(void)
{
	printf("=== Power Stop ===\r\n");
	HAL_Delay(50);	//等待串口发送完毕
	
	LED_OFF;
	
	//UART1;	减少16uA
	HAL_UART_MspDeInit(&DEBUG_UARTX);
	
	__HAL_RCC_GPIOA_CLK_DISABLE();
	__HAL_RCC_GPIOB_CLK_DISABLE();
	__HAL_RCC_GPIOC_CLK_DISABLE();
#if defined (__STM32L0xx_HAL_H) || defined (__STM32L1xx_HAL_H) || defined (__STM32L4xx_HAL_H)
	__HAL_RCC_GPIOH_CLK_DISABLE();
#endif	
	
	// 禁用 调试端口，下面2句函数功能一样！
	HAL_DBGMCU_DisableDBGStopMode();
	//	HAL_DBGMCU_DBG_DisableLowPowerConfig(DBGMCU_STOP);
	
	// 若需要在低功耗模式下调试程序，可以打开此函数
	//HAL_DBGMCU_DBG_EnableLowPowerConfig(DBGMCU_SLEEP | DBGMCU_STOP | DBGMCU_STANDBY);
	
	__HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);	// 清除唤醒标志
	
	HAL_PWR_EnableWakeUpPin(PWR_WAKEUP_PIN1);
	/*## Setting the RTC Wake up time ########################################*/
	/*  RTC Wakeup Interrupt Generation:
	Wakeup Time Base = (RTC_WAKEUPCLOCK_RTCCLK_DIV /(LSE or LSI))
	Wakeup Time = Wakeup Time Base * WakeUpCounter
	= (RTC_WAKEUPCLOCK_RTCCLK_DIV /(LSE or LSI)) * WakeUpCounter
	==> WakeUpCounter = Wakeup Time / Wakeup Time Base
	
	To configure the wake up timer to 4s the WakeUpCounter is:
	RTC_WAKEUPCLOCK_RTCCLK_DIV = RTCCLK_Div16 = 16
	Wakeup Time Base = 16 /(~32768Hz) = ~488.3us
	Wakeup Time = ~4s = 0,410ms  * WakeUpCounter
	==> WakeUpCounter = 4s/488.3us = 8192 */
#ifdef __rtc_H
	// rtc 唤醒采用LSE时钟，第一参数，计数溢出唤醒；第二参数：进行16分配
	HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, 8192, RTC_WAKEUPCLOCK_RTCCLK_DIV16);
#endif
	/* Enter Stop Mode */
	//HAL_PWR_EnterSTOPMode(PWR_MAINREGULATOR_ON, PWR_STOPENTRY_WFI);	// L4 Stop0 @ 107uA
	//HAL_PWR_EnterSTOPMode(PWR_LOWPOWERREGULATOR_ON, PWR_STOPENTRY_WFI);	// L4 Stop1 @ 4.8uA
	HAL_PWREx_EnterSTOP2Mode(PWR_STOPENTRY_WFI);	// L4 Stop2 @ 1.1uA
	
}




/****************************************************************************
* 名    称：
* 功    能： 进入STOP模式
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void LowPower_enter_stop_forUart(void)
{
	UART_WakeUpTypeDef WakeUpSelection; 
	printf("=== Power Stop wakeup for Uart ===\r\n");
	HAL_Delay(50);
	
	//等待串口空闲 
	while(__HAL_UART_GET_FLAG(&DEBUG_UARTX, USART_ISR_BUSY) == SET);  
	while(__HAL_UART_GET_FLAG(&DEBUG_UARTX, USART_ISR_REACK) == RESET);
	
	// 设置唤醒事件 RXNE标志 
	//WakeUpSelection.WakeUpEvent = UART_WAKEUP_ON_READDATA_NONEMPTY;
	// 设置唤醒事件 串口起始位 
	WakeUpSelection.WakeUpEvent = UART_WAKEUP_ON_STARTBIT;
	if (HAL_UARTEx_StopModeWakeUpSourceConfig(&DEBUG_UARTX, WakeUpSelection)!= HAL_OK)
	{
		Error_Handler(); 
	}
	
	// 打开串口中断
	__HAL_UART_ENABLE_IT(&DEBUG_UARTX, UART_IT_WUF);
	
	// 允许UART在Stop模式下运行
	HAL_UARTEx_EnableStopMode(&DEBUG_UARTX); 	
	LED_OFF;
	
	__HAL_RCC_GPIOA_CLK_DISABLE();
	__HAL_RCC_GPIOB_CLK_DISABLE();
	__HAL_RCC_GPIOC_CLK_DISABLE();
#if defined (__STM32L0xx_HAL_H) || defined (__STM32L1xx_HAL_H) || defined (__STM32L4xx_HAL_H)
	__HAL_RCC_GPIOH_CLK_DISABLE();
#endif	
	
	
	HAL_DBGMCU_DisableDBGStopMode();
	// 若需要在低功耗模式下调试程序，可以打开此函数
	//HAL_DBGMCU_DBG_EnableLowPowerConfig(DBGMCU_SLEEP | DBGMCU_STOP | DBGMCU_STANDBY);
	
	__HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);	// 清除唤醒标志
	
	
	/* Enter Stop Mode */
	HAL_PWR_EnterSTOPMode(PWR_LOWPOWERREGULATOR_ON, PWR_STOPENTRY_WFI);
	//....................... Stop ing .........................
	
	
	// 禁用串口唤醒
	HAL_UARTEx_DisableStopMode(&DEBUG_UARTX);
}




/****************************************************************************
* 名    称：
* 功    能： 进入STANDBY模式
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void LowPower_enter_standby(void)
{	
	printf("=== Power standby ===\r\n");
	HAL_Delay(50);
	
	LED_OFF;
	
	//UART1;	减少16uA
	HAL_UART_MspDeInit(&DEBUG_UARTX);
	
#ifdef __STM32L4xx_HAL_H
	Lp_L4Gpio();
#endif	
	
	// 禁用 调试端口 少800uA，下面2句函数功能一样！
	HAL_DBGMCU_DisableDBGStandbyMode();
	//HAL_DBGMCU_DBG_DisableLowPowerConfig(DBGMCU_SLEEP | DBGMCU_STOP | DBGMCU_STANDBY);
	
	// 若需要在低功耗模式下调试程序，可以打开此函数
	//HAL_DBGMCU_DBG_EnableLowPowerConfig(DBGMCU_SLEEP | DBGMCU_STOP | DBGMCU_STANDBY);
	
	HAL_PWR_EnableWakeUpPin(PWR_WAKEUP_PIN1);
	
	__HAL_RCC_GPIOA_CLK_DISABLE();
	__HAL_RCC_GPIOB_CLK_DISABLE();
	__HAL_RCC_GPIOC_CLK_DISABLE();
#if defined (__STM32L0xx_HAL_H) || defined (__STM32L1xx_HAL_H) || defined (__STM32L4xx_HAL_H)
	__HAL_RCC_GPIOH_CLK_DISABLE();
#endif	
	
	__HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);	// 清除唤醒标志
	__HAL_PWR_CLEAR_FLAG(PWR_FLAG_SB);	// 清除待机标志
	
	/*## Setting the RTC Wake up time ########################################*/
	/*  RTC Wakeup Interrupt Generation:
	Wakeup Time Base = (RTC_WAKEUPCLOCK_RTCCLK_DIV /(LSE or LSI))
	Wakeup Time = Wakeup Time Base * WakeUpCounter
	= (RTC_WAKEUPCLOCK_RTCCLK_DIV /(LSE or LSI)) * WakeUpCounter
	==> WakeUpCounter = Wakeup Time / Wakeup Time Base
	
	To configure the wake up timer to 4s the WakeUpCounter is:
	RTC_WAKEUPCLOCK_RTCCLK_DIV = RTCCLK_Div16 = 16
	Wakeup Time Base = 16 /(~32768Hz) = ~488.3us
	Wakeup Time = ~4s = 0,410ms  * WakeUpCounter
	==> WakeUpCounter = 4s/488.3us = 8192  */
#ifdef __rtc_H
	// 该功能可以用Cubme RTC内配置，代码可以参考rtc.c文件内
	// rtc 唤醒采用LSE时钟，第一参数，计数溢出唤醒；第二参数：进行16分配
	HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, 8192, RTC_WAKEUPCLOCK_RTCCLK_DIV16);
#endif
	/* Enter Standby Mode */
	HAL_PWR_EnterSTANDBYMode();
	
}




/****************************************************************************
* 名    称：
* 功    能： 进入 Sleep 模式，只休眠CPU，无需修改外设，任何中断均可唤醒
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void LowPower_enter_Sleep(void)
{
	printf("=== Power Sleep! ===\r\n");
	HAL_Delay(50);
	LED_OFF;
	// 暂停Tick计数
	HAL_SuspendTick();
	
	//停用串口
	__HAL_RCC_USART1_CLK_DISABLE();
	
	// 禁用 调试端口
	HAL_DBGMCU_DisableDBGSleepMode();
	
	// 停止GPIOx 时钟
	__HAL_RCC_GPIOA_CLK_DISABLE();
	__HAL_RCC_GPIOB_CLK_DISABLE();
	__HAL_RCC_GPIOC_CLK_DISABLE();
#if  defined (__STM32L0xx_HAL_H) || defined (__STM32L1xx_HAL_H) || defined (__STM32L4xx_HAL_H)
	__HAL_RCC_GPIOH_CLK_DISABLE();
#endif	
	
	
	// 只有L1 L0系列芯片才有的功能
#if defined (__STM32L0xx_HAL_H) || defined (__STM32L1xx_HAL_H)
	HAL_DBGMCU_DBG_DisableLowPowerConfig(DBGMCU_SLEEP);
#endif
	

	
#if defined (__STM32L4xx_HAL_H)
	// Sleep、Stop模式下 允许个总线上的外设时钟
	// 对应位置 1=允许时钟，0=停止时钟
	RCC->AHB1SMENR  = 0x0; 
	RCC->AHB2SMENR  = 0x0;
	RCC->AHB3SMENR  = 0x0;
	
	RCC->APB1SMENR1 = 0x0;
	RCC->APB1SMENR2 = 0x0; 
	RCC->APB2SMENR  = 0x0;	
#endif
	
	// 进入Sleep模式
	HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON, PWR_SLEEPENTRY_WFI);
	
	// 唤醒后恢复外设时钟
	__HAL_RCC_USART1_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	// 恢复Tick计数
	HAL_ResumeTick();
}




/****************************************************************************
* 名    称：
* 功    能： 退出低功耗模式，初始化外设
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void LowPower_WakeUp(void)
{
#ifdef __rtc_H
	// 禁止唤醒时钟计数，禁用后，需要重新执行 HAL_RTCEx_SetWakeUpTimer_IT 打开计数
	HAL_RTCEx_DeactivateWakeUpTimer(&hrtc);
#endif
	// 如果使用非MSI时钟，请恢复默认时钟
	//SystemClock_Config();
	
	// 清除唤醒标记 减少重复唤醒电流
	if(__HAL_PWR_GET_FLAG(PWR_FLAG_WU) != RESET)
	{
		__HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);	
	}
	
	// 清除待机标志
	if(__HAL_PWR_GET_FLAG(PWR_FLAG_SB) != RESET)
	{
		__HAL_PWR_CLEAR_FLAG(PWR_FLAG_SB); 
	}
	
	
	HAL_PWR_DisableWakeUpPin(PWR_WAKEUP_PIN1);
	
	__GPIOA_CLK_ENABLE();
	__GPIOB_CLK_ENABLE();
	//__GPIOC_CLK_ENABLE();
	//__GPIOH_CLK_ENABLE();
	
	LED_ON;
	
	HAL_UART_MspInit(&DEBUG_UARTX);//重新初始化串口
	
}




/****************************************************************************
* 名    称：
* 功    能： 检测唤醒模式
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void LowPower_WakeUpCheck(void)
{
	
}



//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                                      L4 专属功能函数
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#if defined (__STM32L4xx_HAL_H)

/****************************************************************************
* 名    称：
* 功    能： L4 GPIO低功耗模式
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void Lp_L4Gpio(void)
{
	HAL_PWREx_EnableGPIOPullDown(PWR_GPIO_A, PWR_GPIO_BIT_0 | PWR_GPIO_BIT_14 |PWR_GPIO_BIT_9 | PWR_GPIO_BIT_10);	// 保持key1和SWDCLK的电平
	HAL_PWREx_EnableGPIOPullUp(PWR_GPIO_A,  PWR_GPIO_BIT_13 );	// 保持串口和SWDIO的电平
	HAL_PWREx_EnableGPIOPullUp(PWR_GPIO_B,PWR_GPIO_BIT_1);// 保持LED电平
	HAL_PWREx_EnablePullUpPullDownConfig();
}



/****************************************************************************
* 名    称：
* 功    能： 进入Shutdown模式 @ 0.04uA
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void LowPower_enter_Shutdown(void)
{
	printf("=== Power Shutdown ===\r\n");
	HAL_Delay(50);	//等待串口发送完毕
	LED_OFF;
	
	//UART1;	减少16uA
	HAL_UART_MspDeInit(&DEBUG_UARTX);
	
	Lp_L4Gpio();
	
	/* Enable wakeup pin WKUP1 */
	HAL_PWR_EnableWakeUpPin(PWR_WAKEUP_PIN1);
	
	// 禁用 调试端口，下面2句函数功能一样！
	HAL_DBGMCU_DisableDBGStopMode();
	//	HAL_DBGMCU_DBG_DisableLowPowerConfig(DBGMCU_STOP);
	
	// 若需要在低功耗模式下调试程序，可以打开此函数
	//HAL_DBGMCU_DBG_EnableLowPowerConfig(DBGMCU_SLEEP | DBGMCU_STOP | DBGMCU_STANDBY);
	
	__HAL_RCC_GPIOA_CLK_DISABLE();
	__HAL_RCC_GPIOB_CLK_DISABLE();
	__HAL_RCC_GPIOC_CLK_DISABLE();
	__HAL_RCC_GPIOH_CLK_DISABLE();
	
	__HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);	// 清除唤醒标志
	
#ifdef __rtc_H
	// rtc 唤醒采用LSE时钟，第一参数，计数溢出唤醒；第二参数：进行16分配
	HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, 8192, RTC_WAKEUPCLOCK_RTCCLK_DIV16);
#endif
	
	/* Enter the Shutdown mode */
	HAL_PWREx_EnterSHUTDOWNMode();
}
#endif
//------------------------------------------------------------------------------
//                                                        L4 专属功能函数		END
//------------------------------------------------------------------------------





//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                                        L4，L0 专属功能函数
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#if defined (__STM32L0xx_HAL_H) || defined (__STM32L4xx_HAL_H)
/****************************************************************************
* 名    称：
* 功    能： 低频率下的延时函数
* 入口参数： 
* 出口参数：
****************************************************************************/
void LP_DelayMS(uint32_t delay)
{
	uint32_t ms = 265;
	uint32_t reload;
	switch( __HAL_RCC_GET_MSI_RANGE() )
	{
	  case RCC_MSIRANGE_0:
		ms = 15;
		break;
		
	  case RCC_MSIRANGE_1:
		ms = 32;
		break;
		
	  case RCC_MSIRANGE_2:
		ms = 65;
		break;
		
	  case RCC_MSIRANGE_3:
		ms = 131;
		break;
		
	  case RCC_MSIRANGE_4:
		ms = 265;
		break;
	  case RCC_MSIRANGE_5:
		// 暂不支持
		break;
	  case RCC_MSIRANGE_6:
		// 暂不支持
		break;
	  default:
		
		break;
	}
	
	while(--delay>0){
		reload = ms;
		while(--reload>0){
		}
	}
}


/****************************************************************************
* 名    称：
* 功    能： 进入 LpRun 模式
* 入口参数： 
* 出口参数：
* LpRun 模式进入条件:
*			1>只能使用MSI时钟，并且频率>=131Khz
*			2>降低FLASH性能
*			3>内部稳压进入低功耗模式
****************************************************************************/
void LowPower_LpRun(void)
{
	printf("=== Power Lp Run! ===\r\n");
	LED_OFF;
	
	// 内部稳压进入低功耗模式，需要降低Flash性能，增加唤醒时间=
	// 禁用Flash预存取，降低性能，降低功耗
	__HAL_FLASH_PREFETCH_BUFFER_DISABLE();
	// Sleep模式下，可以Flash进入低功耗模式
	__HAL_FLASH_SLEEP_POWERDOWN_ENABLE();
	
#if defined (__STM32L4xx_HAL_H)
	// Sleep、Stop模式下 允许个总线上的外设时钟
	// 对应位置 1=允许时钟，0=停止时钟
	RCC->AHB1SMENR  = 0x0; 
	RCC->AHB2SMENR  = 0x0;
	RCC->AHB3SMENR  = 0x0;
	
	RCC->APB1SMENR1 = 0x0;
	RCC->APB1SMENR2 = 0x0; 
	RCC->APB2SMENR  = 0x0;	
#endif
	
	__HAL_RCC_GPIOC_CLK_DISABLE();
	__HAL_RCC_GPIOH_CLK_DISABLE();
	//停用串口
	__HAL_RCC_USART1_CLK_DISABLE();
	
	// 挂起Tick定时器
	HAL_SuspendTick();
	// 降低MSI时钟频率
	__HAL_RCC_MSI_RANGE_CONFIG(RCC_MSIRANGE_0);
	
	
	// 进入 LPRUN 模式
	HAL_PWREx_EnableLowPowerRunMode();
	
	// 等待稳压器进入低功耗模式 
#if defined (__STM32L0xx_HAL_H) 
	while(__HAL_PWR_GET_FLAG(PWR_FLAG_REGLP) == RESET)
	{
	}
#endif
#if defined (__STM32L4xx_HAL_H)
	while(__HAL_PWR_GET_FLAG(PWR_FLAG_REGLPS) == RESET)
	{
	}
#endif
	// *<------------------------------- 低功耗运行模式下，用户执行代码
	// 等待按键按下
	while(KEY_STATUS == GPIO_PIN_RESET)
	{
		LED_TOG;
		// 由于时钟切换，导致原Delay函数错误，使用轮询方式延时
		LP_DelayMS(200);	
	}
	
	// 等待按键释放
	while(KEY_STATUS != GPIO_PIN_RESET)
	{
	}
	// *<------------------------------- 低功耗运行模式下，用户执行代码 END
	
	
	// 退出 LPRUN 模式
	HAL_PWREx_DisableLowPowerRunMode();
	
	// 等待稳压器恢复
#if defined (__STM32L0xx_HAL_H) 
	while(__HAL_PWR_GET_FLAG(PWR_FLAG_REGLP) != RESET)
	{
	}
#endif
#if defined (__STM32L4xx_HAL_H)
	while(__HAL_PWR_GET_FLAG(PWR_FLAG_REGLPS) == RESET)
	{
	}
#endif
	// 恢复MSI时钟频率
	__HAL_RCC_MSI_RANGE_CONFIG(RCC_MSIRANGE_6);
	// 恢复Tick定时器
	HAL_ResumeTick();
	//恢复串口时钟
	__HAL_RCC_USART1_CLK_ENABLE();
}



/****************************************************************************
* 名    称：
* 功    能： 进入 Lpsleep 模式
* 入口参数： 
* 出口参数：
* Lpsleep 模式进入条件:
*			1>只能使用MSI时钟，并且频率>=131Khz
*			2>降低FLASH性能
*			3>内部稳压进入低功耗模式
****************************************************************************/
void LowPower_enter_Lpsleep(void)
{
	printf("=== Low Power Sleep! ===\r\n");
	LED_OFF;
	
	// 内部稳压进入低功耗模式，需要降低Flash性能，增加唤醒时间=
	// 禁用Flash预存取，降低性能，降低功耗
	__HAL_FLASH_PREFETCH_BUFFER_DISABLE();
	// Sleep模式下，可以Flash进入低功耗模式
	__HAL_FLASH_SLEEP_POWERDOWN_ENABLE();
	
	
	// 暂停Tick计数
	HAL_SuspendTick();
	
	//停用串口
	__HAL_RCC_USART1_CLK_DISABLE();
	
	// 禁用 调试端口
	HAL_DBGMCU_DisableDBGSleepMode();
	//HAL_DBGMCU_DBG_DisableLowPowerConfig(DBGMCU_SLEEP);
	
#if defined (__STM32L4xx_HAL_H)
	// Sleep、Stop模式下 允许个总线上的外设时钟
	// 对应位置 1=允许时钟，0=停止时钟
	RCC->AHB1SMENR  = 0x0; 
	RCC->AHB2SMENR  = 0x0;
	RCC->AHB3SMENR  = 0x0;
	
	RCC->APB1SMENR1 = 0x0;
	RCC->APB1SMENR2 = 0x0; 
	RCC->APB2SMENR  = 0x0;	
	
	Lp_L4Gpio();
#endif
	
	
	//__HAL_RCC_GPIOA_CLK_DISABLE();
	//__HAL_RCC_GPIOB_CLK_DISABLE();
	__HAL_RCC_GPIOC_CLK_DISABLE();
	__HAL_RCC_GPIOH_CLK_DISABLE();
	
	//切换MSI时钟频率 65.536 KHz
	__HAL_RCC_MSI_RANGE_CONFIG(RCC_MSIRANGE_0);
	
	
	// 进入LPSleep模式,内部稳压进入低功耗模式
	HAL_PWR_EnterSLEEPMode(PWR_LOWPOWERREGULATOR_ON, PWR_SLEEPENTRY_WFI);
	
	
	//恢复MSI时钟频率 4.2Mhz
	__HAL_RCC_MSI_RANGE_CONFIG(RCC_MSIRANGE_6);
	
	__GPIOA_CLK_ENABLE();
	__GPIOB_CLK_ENABLE();
	__HAL_RCC_USART1_CLK_ENABLE();
	
	// 恢复Tick计数
	HAL_ResumeTick();
}

#endif
//------------------------------------------------------------------------------
//                                                L4,L0 专属功能函数		END
//------------------------------------------------------------------------------



/********************** (C) COPYRIGHT Waiman *********  END OF FILE  *********/

