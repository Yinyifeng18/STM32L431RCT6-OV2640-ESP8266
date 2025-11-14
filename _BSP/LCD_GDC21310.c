/**
  ******************************************************************************
  * @file    LCD_GDC21310.c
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


/* Includes ------------------------------------------------------------------*/
#include "LCD_GDC21310.h"

// 使用外部VLCD引脚电源可以降低功耗 @VoltageSource
// 降低频率可以降低功耗	@LCD_PRESCALER_16
// 减少脉冲持续时间（液晶导通时间）可以降低功耗，效果比较明显	@PulseOnDuration


// 符号显示开关变量
static FlagStatus temperature = SET;
static FlagStatus humidity = SET;


//字符阵列
//需要根据字段对应的IO口修改
const uint8_t NumberMap[]=
{
	(SE_A | SE_B | SE_C | SE_D | SE_E | SE_F ),//0
	(SE_B | SE_C ),//1
	(SE_A | SE_B | SE_D | SE_E |  SE_G),//2
	(SE_A | SE_B | SE_C | SE_D |  SE_G),//3
	(SE_B | SE_C | SE_F | SE_G),//4
	(SE_A | SE_C | SE_D | SE_F | SE_G),//5
	(SE_A | SE_C | SE_D | SE_E | SE_F | SE_G),//6
	(SE_A | SE_B | SE_C ),//7
	(SE_A | SE_B | SE_C | SE_D | SE_E | SE_F | SE_G),//8
	(SE_A | SE_B | SE_C | SE_D | SE_F | SE_G),//9
	0,
};


/**
  * @brief This function Clear the whole LCD RAM.
  * @param None
  * @retval None
  */
void BSP_LCD_GLASS_Clear(void)
{
  HAL_LCD_Clear(&hlcd); 
}



/**
  * @brief 显示符号
  * @param None
  * @retval None
  */
void LCD_SymbolDisplay(void)
{
	/* bar0 bar2 */
	if(temperature==SET)
	{
		HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER0, (~SE_H), SE_H);
	}else{
		HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER0, (~SE_H), 0);
	}
	
	if(humidity==SET)
	{
		HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER0, (~(SE_H<<2)), (SE_H<<2));
	}else{
		HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER0, (~(SE_H<<2)), 0);
	}
}


/**
  * @brief 转化一个字符并存到显示RAM中
  * @param point = 位置，num = 0~9，
  * @retval None
  */
void ShowSingleNum(uint8_t point,uint8_t num)
{
	uint8_t i=0;
	HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER0, (~(SE_A<<point)), ((NumberMap[num]&SE_A)<<point));

	i +=2;
	HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER2, (~(0x03<<point)), (((NumberMap[num]>>i)&0x03)<<point));

	i +=2;
	HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER4, (~(0x03<<point)), (((NumberMap[num]>>i)&0x03)<<point));

	i +=2;
	HAL_LCD_Write(&hlcd, LCD_RAM_REGISTER6, (~(0x03<<point)), (((NumberMap[num]>>i)&0x03)<<point));
}


/**
  * @brief 显示一个0~99数字
  * @param num = 0~99
  * @retval None
  */
void LCD_DisplayNum(uint8_t num)
{
	if(num>99) return;
	uint8_t ten = num/10;
	uint8_t unit = num%10;
	if(ten==0) ten=10;
	ShowSingleNum(0,ten);
	ShowSingleNum(2,unit);

	LCD_SymbolDisplay();
	// 请求更新
	//HAL_LCD_UpdateDisplayRequest(&hlcd);
	hlcd.Instance->SR |= LCD_SR_UDR;// 更新显示请求
}





/**
  * @brief 控制符号显示方式
  * @param None
  * @retval None
  */
void LCD_Symbol(uint8_t symbol)
{
	switch( symbol )
	{
	  case SYMBOL_BOTE:
		temperature=SET;
		humidity=SET;
		break;
		
	  case SYMBOL_TEMP:
		temperature=SET;
		humidity=RESET;
		break;
		
	  case SYMBOL_HUMI:
		temperature=RESET;
		humidity=SET;
		break;
		
	  default:
		temperature=RESET;
		humidity=RESET;
		break;
	}
}


/********************** (C) COPYRIGHT Waiman *********  END OF FILE  *********/

