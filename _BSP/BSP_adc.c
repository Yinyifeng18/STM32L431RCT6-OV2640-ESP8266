/*
* @file    
* @brief  
* File name:   BSP_drive.c
* $Revision:    
* $Date:
* Traceability information:  
* Deviation(s) from standards:  

 Copyright (c) 2017, Waiman
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.

******************************************************************************/

/*****************************************************************************/
/* Included header files                                                     */
/*****************************************************************************/
#include "BSP_adc.h"


/*****************************************************************************/
/* Private macros                                                            */
/*****************************************************************************/

/*
// AVG = SUM / ADC_SIMPLE_NUM * 3300mV / 4096
// AVG = SUM / ADC_SIMPLE_NUM * 1650mV / 2048	
// AVG = SUM * 165mV / 2048		@1650/10 =165
// AVG = (SUM * 165mV ) >>11;

#if ((defined ADC_SIMPLE_NUM) && (ADC_SIMPLE_NUM != 0))
#define ADC_MV 		((uint16_t)(1650/ADC_SIMPLE_NUM))
#else
#define ADC_SIMPLE_NUM		(5)	// 采样次数
#define ADC_MV 		((uint16_t)(1650/ADC_SIMPLE_NUM))
#endif
*/
// 3300mV / 4096
// 850mV / 1024			>>10
#define ADC_MV 		((uint16_t)(850))


static ADC_HandleTypeDef*	ADC_IP;
static DMA_HandleTypeDef*	DMA_IP;


/*****************************************************************************/
/* Private constants & variables                                             */
/*****************************************************************************/

// 计算电压值	 
uint32_t ADC_Converted[ADC_CH_MAX];

// AD转换结果
uint16_t ADC_Sample[ ADC_CH_MAX * ADC_SIMPLE_NUM ];
uint32_t DMA_Complete_Count=0;



/*****************************************************************************/
/* Public constants & variables                                              */
/*****************************************************************************/



/*****************************************************************************/
/* Public API functions                                                     */
/*****************************************************************************/

//=====================================================================//
//Description: HAL_ADC_ConvCpltCallback;
//Brief: 	ADC转换完成 DMA回调函数
//=====================================================================//
void  HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	uint8_t i,ch;
	uint32_t sum[ADC_CH_MAX]={0};
	uint16_t *adcValue = ADC_Sample;
	
	// 轮询样本次数
	for(i=0;i<ADC_SIMPLE_NUM;i++){
		// 轮询通道
		// 先取当前指针的内容，然后指针+1 *(p++)
		for(ch=0;ch<ADC_CH_MAX;ch++)
			sum[ch] += (*(adcValue++) & 0x0000FFF);
	}
	
	for(ch=0;ch<ADC_CH_MAX;ch++)
		ADC_Converted[ch] = sum[ch]>>ADC_EXPONENT;
//	for(ch=0;ch<ADC_CH_MAX;ch++)
//		ADC_Converted[ch] = (sum[ch]*ADC_MV)>>11;		// mv值
//		//ADC_Converted[ch] = sum[ch] /ADC_SIMPLE_NUM;	// ADC值
//		
//	ADC_Converted[2] += 100;	// 修正二极管压降
	DMA_Complete_Count++; 
}


//=====================================================================//
//Description: BSP_ADC_Stop;
//Brief: 	DMA_ADC 转换启动
//=====================================================================//
void  BSP_ADC_StartWithDMA(ADC_HandleTypeDef* hADC, DMA_HandleTypeDef* hDMA)
{
	ADC_IP = hADC;
	DMA_IP = hDMA;
	//HAL_ADCEx_Calibration_Start(ADC_IP);
	/* 启动ADC转换并使能DMA传输和中断 */
	// 转换次数= 通道 * 采样次数
	HAL_ADC_Start_DMA(ADC_IP,(uint32_t*)ADC_Sample,(ADC_CH_MAX * ADC_SIMPLE_NUM));  	
}



//=====================================================================//
//Description: BSP_ADC_Stop;
//Brief: 	DMA_ADC 转换停止
//=====================================================================//
void  BSP_ADC_Stop(void)
{
	HAL_ADC_Stop_DMA(ADC_IP);
}



//=====================================================================//
//Description: BSP_ADC_GetCh;
//Brief: 	获取ADC转换后的ADC值
//Input:	channel 通道
//Return:	Adc转换后的平均值
//=====================================================================//
uint16_t  BSP_ADC_GetCh(uint8_t channel)
{
	if(channel >= ADC_CH_MAX) return 0;
	return ADC_Converted[channel];
}


//=====================================================================//
//Description: BSP_ADC_GetVoltage;
//Brief: 	获取ADC转换后的电压值
//Input:	channel 通道
//Return:	转换成电压值，单位mV
//=====================================================================//
uint16_t  BSP_ADC_GetVoltage(uint8_t channel)
{
	uint16_t voltage;
	if(channel >= ADC_CH_MAX) return 0;
	
	voltage = (ADC_Converted[channel]*ADC_MV)>>10;	// mv值
	
	if(channel==0){
		
		voltage = voltage*50/3;
		voltage += 700;	// 修正二极管压降
	}
	
	return voltage;
}


//=====================================================================//
//Description: BSP_ADC_GetCurrent;
//Brief: 	获取ADC转换后的电压值
//Input:	channel 通道
//Return:	转换成电流值，单位mA
//=====================================================================//
uint16_t  BSP_ADC_GetCurrent(uint8_t channel)
{
	uint16_t current;
	
	if(channel >= ADC_CH_MAX) return 0;
	
	current = (ADC_Converted[channel]*ADC_MV)>>10;	// mv值
	current = (uint16_t)(current * 12);

	return current;
}

//=====================================================================//
//Description: BSP_ADC_GetTimes;
//Brief: 	获取DMA转换次数 
//=====================================================================//
uint16_t  BSP_ADC_GetTimes(void)
{
	uint16_t tmp = DMA_Complete_Count;
	DMA_Complete_Count=0;
	return tmp;
}



//=====================================================================//
//Description: BSP_ADC_Entel_Half;
//Brief: 	 ADC,DMA进入停机模式  
//=====================================================================//
void BSP_ADC_Entel_Half(void)
{
	HAL_ADC_Stop_DMA(ADC_IP);	// 停止ADC DMA
	//__HAL_RCC_ADC1_CLK_DISABLE();	// 停止ADC时钟
	__HAL_RCC_ADC_CLK_DISABLE();
	
	// 
	HAL_NVIC_DisableIRQ(DMA1_Channel1_IRQn);	// 禁用DMA中断
	//HAL_DMA_DeInit(&hdma_adc1);
	// 清除标记
	__HAL_DMA_CLEAR_FLAG(DMA_IP, __HAL_DMA_GET_TC_FLAG_INDEX(DMA_IP));
	__HAL_DMA_CLEAR_FLAG(DMA_IP, __HAL_DMA_GET_TE_FLAG_INDEX(DMA_IP));
	__HAL_DMA_CLEAR_FLAG(DMA_IP, __HAL_DMA_GET_HT_FLAG_INDEX(DMA_IP));
	__HAL_RCC_DMA1_CLK_DISABLE();  // 停止DMA时钟
	
}




//=====================================================================//
//Description: BSP_ADC_Exit_Half;
//Brief: 	ADC,DMA换醒目后，进入正常工作状态  
//=====================================================================//
void BSP_ADC_Exit_Half(void)
{
	MX_DMA_Init();	// 开启DAM 时钟，中断
	
	//__HAL_RCC_ADC1_CLK_ENABLE();	// 开启ADC时钟
	__HAL_RCC_ADC_CLK_ENABLE();	// 开启ADC时钟
	BSP_ADC_StartWithDMA(ADC_IP,DMA_IP);	// 启动转换
}


__weak void ADC_Printf(void)
{
  uint8_t ch=0;
  printf("\r\n ADC count=%d\r\n",BSP_ADC_GetTimes());
  for(ch=0;ch<1;ch++)
  {
    printf("CH:%d =%4d \t=%5dmV \t=%5dmA\r\n",ch,BSP_ADC_GetCh(ch),BSP_ADC_GetVoltage(ch),BSP_ADC_GetCurrent(ch));
  }
}

