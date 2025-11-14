/*!
 ***************************************************************************************
 *
 *  Copyright ? 2017-2018 yifneg. All Rights Reserved.
 *
 * \file      FlashDeal.c
 * \author    yifeng
 * \version   1.0
 * \date      2024年5月7日
 * \brief     FLAHS操作源程序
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
#include "FlashDeal.h"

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
static uint32_t GetPage(uint32_t Addr);
static uint32_t GetBank(uint32_t Addr);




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
static FLASH_EraseInitTypeDef EraseInitStruct;
static uint32_t PAGEError = 0;

unsigned char WriteData[20] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x00,
                               0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x10};
unsigned char ReadData[20];

/*=======================================================================================
                             本源程序文件内部使用的局部变量定义                          
=======================================================================================*/




/*
*****************************************************************************************
                            　       程序指令代码清单
*****************************************************************************************
*/




/*!
 * \fn     FlashDeal_Test
 * \brief  读写测试 
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void FlashDeal_Test(void)
{
  BSP_Flash_Erase_Area(ADDR_FLASH_PAGE_96, ADDR_FLASH_PAGE_127);

  BSP_Flash_Program(ADDR_FLASH_PAGE_96, WriteData, 20);
  BSP_Flash_Read(ReadData, 20, ADDR_FLASH_PAGE_96);
}



/*!
 * \fn     BSP_Flash_Erase_Area
 * \brief  擦除区域
 *          
 * \param  [in] uint32_t START_ADDR   #
 * \param  [in] uint32_t END_ADDR     #
 * 
 * \retval void
 */
void BSP_Flash_Erase_Area(uint32_t START_ADDR, uint32_t END_ADDR)
{
  BSP_Flash_Erase(START_ADDR, END_ADDR);
}


/**
  * @brief  Gets the page of a given address
  * @param  Addr: Address of the FLASH Memory
  * @retval The page of a given address
  */
static uint32_t GetPage(uint32_t Addr)
{
  uint32_t page = 0;
  
  if (Addr < (FLASH_BASE + FLASH_BANK_SIZE))
  {
    /* Bank 1 */
    page = (Addr - FLASH_BASE) / FLASH_PAGE_SIZE;
  }
  else
  {
    /* Bank 2 */
    page = (Addr - (FLASH_BASE + FLASH_BANK_SIZE)) / FLASH_PAGE_SIZE;
  }
  
  return page;
}

/**
  * @brief  Gets the bank of a given address
  * @param  Addr: Address of the FLASH Memory
  * @retval The bank of a given address
  */
static uint32_t GetBank(uint32_t Addr)
{
  return FLASH_BANK_1;
}


/*!
 * \fn     BSP_Flash_Erase
 * \brief  擦除FLASH
 *          
 * \param  [in] uint32_t START_ADDR   #
 * \param  [in] uint32_t END_ADDR     #
 * 
 * \retval void
 */
void BSP_Flash_Erase(uint32_t START_ADDR, uint32_t END_ADDR)
{
  uint32_t FirstPage = 0, NbOfPages = 0, BankNumber = 0; 
  /*## 1>- 先解锁 -----------------------------------------*/
  HAL_FLASH_Unlock();
  
  // 当选项字节（option byte）加载到 FLASH_OBR 寄存器时出错, 会导致FLASH_FLAG_OPTVERR错误
  // 该错误可能导致编程失败，这里不读写option byte，所以先清除
  __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_OPTVERR);
  
  
  /* Get the 1st page to erase */
  FirstPage = GetPage(START_ADDR);
  /* Get the number of pages to erase from 1st page */
  NbOfPages = GetPage(END_ADDR) - FirstPage + 1;
  /* Get the bank */
  BankNumber = GetBank(START_ADDR);
  /* Fill EraseInit structure*/
  EraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;	// 刷除方式
  EraseInitStruct.Banks       = BankNumber;
  EraseInitStruct.Page        = FirstPage;				// 起始地址
  EraseInitStruct.NbPages     = NbOfPages;
  
  /*## 2>- 刷除页 -----------------------------------------*/
  if (HAL_FLASHEx_Erase(&EraseInitStruct, &PAGEError) != HAL_OK)
  {
    while (1)
    {
    }
  }
  
  /*## 3>- 上锁保护 -----------------------------------------*/
  HAL_FLASH_Lock();
}


/*!
 * \fn     BSP_Flash_Program
 * \brief  写操作
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void BSP_Flash_Program(uint32_t Address, uint8_t *Data, uint32_t Len)
{
  uint32_t i;
  uint64_t writeData=0xFFFFFFFFFFFFFFFF;
  uint32_t  SectorNum;
  uint32_t  LastLen;
  uint8_t   Temp[8] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
  uint32_t  Addr = 0;
  
  /*## 1>- 先解锁 -----------------------------------------*/
  HAL_FLASH_Unlock();

  SectorNum = Len/8;
  LastLen = Len%8;

  for(i = 0; i < SectorNum; i++)
  {
    /* 封装成uint64_t数据 */
    writeData = (uint64_t)Data[Addr+7]<<56|(uint64_t)Data[Addr+6]<<48|(uint64_t)Data[Addr+5]<<40|(uint64_t)Data[Addr+4]<<32|
                (uint64_t)Data[Addr+3]<<24|(uint64_t)Data[Addr+2]<<16|(uint64_t)Data[Addr+1]<<8|(uint64_t)Data[Addr];

    /*## 2>- 写入数据 ----------------------------------------- */
    if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, Address, writeData) == HAL_OK)
    {
      Address = Address + 8;
      Addr = Addr + 8;
    }
    else
    {
      while (1)
      {
      }
    }
  }

  if(LastLen != 0)
  {
    for(i = 0; i < LastLen; i++)
      Temp[i] = Data[SectorNum*8+i];

    /* 封装成uint64_t数据 */
    writeData=((uint64_t)Temp[7]<<56|(uint64_t)Temp[6]<<48|(uint64_t)Temp[5]<<40|(uint64_t)Temp[4]<<32|
               (uint64_t)Temp[3]<<24|(uint64_t)Temp[2]<<16|(uint64_t)Temp[1]<<8|(uint64_t)Temp[0]);

    /*## 2>- 写入数据 -----------------------------------------*/
    if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, Address, writeData) == HAL_OK)
    {
      Address = Address + 8;
      Addr = Addr + 8;
    }
    else
    {
      while (1)
      {
      }
    }
      
  }

  
  /*## 3>- 上锁保护 -----------------------------------------*/
  HAL_FLASH_Lock();
}


/**
* @brief  BSP_Flash_Read
* @param  None
* @retval None
*/
void BSP_Flash_Read(void *pBuffer, uint32_t length, uint32_t ReadAddress)
{
  uint64_t add = ReadAddress;
  uint64_t *pSrc;
	 uint64_t data64 = 0;

  pSrc  = pBuffer;
  
  for(add = ReadAddress; add < length+ReadAddress; add += 8)
  {
    data64 = *(__IO uint64_t *)add;
    *pSrc = data64;
    pSrc++;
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



