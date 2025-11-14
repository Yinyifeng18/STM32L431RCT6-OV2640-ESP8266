/*******************************************************************************
* @file    BSP_drive.c
* @author  Waiman
* @version V1.0.0
* @date    21-January-2018
* @brief   Evaluation board specific configuration file.
********************************************************************************
* @attention
*
* <h2><center>&copy; COPYRIGHT 2018 Waiman </center></h2>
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


/*****************************************************************************/
/* Included header files                                                     */
/*****************************************************************************/
#include "BSP_drive.h"
#define EXTI_MODE             0x10000000U
/*===========================================================================*/
/*============================================================      I2C      */
/*===========================================================================*/
#if defined (__i2c_H)

// 指向I2C实例的指针，方便引用，使用前请根据I2C接口修改
static I2C_HandleTypeDef *HI2C = &hi2c1;

//***********************************
//写入一个字节
//***********************************
uint8_t I2C_Write(uint8_t slaveAddress, uint8_t regAddress, uint8_t regData)
{
    uint8_t rxData[2] = {regAddress,regData};
    return HAL_I2C_Master_Transmit(HI2C,slaveAddress,rxData,2,50);
}



//***********************************
//写入多个字节
//***********************************
uint8_t I2C_WriteBulk(uint8_t slaveAddress, uint8_t regAddress, uint8_t size, uint8_t *data)
{
    uint8_t reStr = HAL_ERROR;
    reStr = HAL_I2C_Mem_Write(HI2C,slaveAddress, regAddress, I2C_MEMADD_SIZE_8BIT,data, size,50);
    return reStr;
}



//***********************************
//读取一个字节
//***********************************
uint8_t I2C_Read(uint8_t slaveAddress, uint8_t regAddress)
{
    uint8_t reStr;
    uint8_t data=0;
    reStr=I2C_ReadBulk(slaveAddress, regAddress,  1, &data);
    if(reStr) return 0; // 错误返回0
    return data;	// 正确返回数据
}



//***********************************
//读取多个字节
//***********************************
uint8_t I2C_ReadBulk(uint8_t slaveAddress, uint8_t regAddress, uint8_t size, uint8_t *data)
{
    uint8_t reStr;
    reStr=HAL_I2C_Master_Transmit(HI2C,slaveAddress,&regAddress,1,50);
    if(reStr) return reStr;
    reStr=HAL_I2C_Master_Receive(HI2C,slaveAddress,data,size,50);
    if(reStr) return reStr;
    return HAL_OK;
}



//***********************************
//搜索I2C设备地址
//***********************************
void I2C_SeachDev(void)
{
    uint8_t i;
    printf("----------I2C DEVICE-------------");
    for (i=1; i<127; i++)
    {
		if(HAL_I2C_IsDeviceReady(HI2C,(i<<1),3,50)==HAL_OK)
			printf("Device %d : 0x%02X \r\n",i,(i<<1));
#if defined (__wwdg_H)	// SPI
		BSP_WWDG_Refresh();
#endif
    }
}
#endif	//============================================================   I2C END





/*===========================================================================*/
/*============================================================      SPI      */
/*===========================================================================*/
#if defined (__spi_H)	// SPI

//***********************************
//读写一个字节
//***********************************
uint8_t SPI_Byte(SPI_HandleTypeDef *hspi,uint8_t txData)
{
    uint8_t rxData;
    uint16_t retry=0;

    while(__HAL_SPI_GET_FLAG(hspi, SPI_FLAG_TXE) == RESET)
    {
        retry++;
        if (retry>500) break;
    };
    retry=0;
    hspi->Instance->DR = txData;
    while(__HAL_SPI_GET_FLAG(hspi, SPI_FLAG_RXNE) == RESET)
    {
        retry++;
        if (retry>500) break;
    };
    rxData = hspi->Instance->DR;
    return rxData;

}



//***********************************
//读写多个字节
//***********************************
HAL_StatusTypeDef SPI_Bulk(SPI_HandleTypeDef *hspi, uint8_t *txData, uint8_t *rxData, uint8_t size)
{
    uint16_t retry=0;
    __HAL_SPI_ENABLE(hspi);
//	do{
//		if(hspi->Lock == HAL_UNLOCKED)
//		{
//			hspi->Lock = HAL_LOCKED;
//			break;
//		}
//	}while (1);
//	hspi->State       = HAL_SPI_STATE_BUSY_TX;
//	hspi->ErrorCode   = HAL_SPI_ERROR_NONE;

    for(uint16_t i = 0; i < size; i++)
    {
        while(__HAL_SPI_GET_FLAG(hspi, SPI_FLAG_TXE) == RESET)
        {
            retry++;
            if (retry>500) break;
        };
        hspi->Instance->DR = txData[i];
        retry=0;
        while(__HAL_SPI_GET_FLAG(hspi, SPI_FLAG_RXNE) == RESET)
        {
            retry++;
            if (retry>500) break;
        };
        rxData[i] = hspi->Instance->DR;
    }

//	hspi->State = HAL_SPI_STATE_READY;
//	__HAL_UNLOCK(hspi);
    __HAL_SPI_DISABLE(hspi);
    return HAL_OK;
}


#endif	//============================================================   SPI END



/**====================================================================
  * @brief  GPIO初始化
  * @param
  * @retval None
=====================================================================*/
void BSP_GPIO_Config(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, uint32_t GPIO_Mode, uint32_t Pull_Speed)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
    GPIO_InitStructure.Pin  = GPIO_Pin;
    GPIO_InitStructure.Mode = GPIO_Mode;
    // 					输入										中断								模拟
    if((GPIO_Mode==GPIO_MODE_INPUT) || (AS_EQUALBIT(GPIO_Mode,EXTI_MODE)) || (GPIO_Mode==GPIO_MODE_ANALOG))
    {
        GPIO_InitStructure.Pull  = Pull_Speed;	// HAL底层驱动:模拟状态不理会Pull参数
    } else {
        GPIO_InitStructure.Speed = Pull_Speed;
    }
    HAL_GPIO_Init(GPIOx, &GPIO_InitStructure);
}


/*******************************************************************************
* Function Name : BSP_SetSWD
* Description   : 是否允许SWD调试端口
* Input         :
*******************************************************************************/
//void BSP_SetSWD( FunctionalState State )
//{
//	if(State != DISABLE) {	// 工作状态
//		__HAL_AFIO_REMAP_SWJ_NOJTAG();
//	}else{
//		__HAL_AFIO_REMAP_SWJ_DISABLE() ;
//	}
//}


