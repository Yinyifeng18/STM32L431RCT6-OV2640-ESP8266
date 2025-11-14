/*!
 ***************************************************************************************
 *
 *  Copyright ? 517-518 yifneg. All Rights Reserved.
 *
 * \file      SccbDeal.c
 * \author    yifeng
 * \version   1.0
 * \date      523年11月3日
 * \brief     SCCB 接口源程序
 *
 *--------------------------------------------------------------------------------------
 * \attention
 *
 *
 ***************************************************************************************
 */

/*****************************************************************************************
 change history: 
    1.date  : 523年11月3日
      author: yifeng
      change: create file

*****************************************************************************************/


/*========================================================================================
                                 本源程序包括的头文件                                     
建议：包含本项目的文件使用 #include "文件名.扩展名"，                                   
      包含系统库的文件使用 #include <文件名.扩展名> 。                                    
========================================================================================*/
#include "SccbDeal.h"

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


/*=======================================================================================
                             本源程序文件内部使用的局部变量定义                          
=======================================================================================*/




/*
*****************************************************************************************
                            　       程序指令代码清单
*****************************************************************************************
*/


//初始化SCCB接口
//CHECK OK
/*!
 * \fn     SCCBDeal_Init
 * \brief  初始化SCCB接口
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void SCCBDeal_Init(void)
{      
  GPIO_InitTypeDef GPIO_InitStruct;

  __HAL_RCC_GPIOB_CLK_ENABLE();

  GPIO_InitStruct.Pin = SCCB_SCL_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(SCCB_SCL_PORT, &GPIO_InitStruct);
  
  
  GPIO_InitStruct.Pin = SCCB_SDA_PIN;     
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;   
  GPIO_InitStruct.Pull = GPIO_PULLUP;   
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(SCCB_SDA_PORT, &GPIO_InitStruct);

  SCCB_SCL_H();
  SCCB_SDA_H();
}    

/*!
 * \fn     SCCB_SDA_OUT
 * \brief  SDA输出配置
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void SCCB_SDA_OUT(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;

  __HAL_RCC_GPIOB_CLK_ENABLE();
  
  GPIO_InitStruct.Pin = SCCB_SDA_PIN;     
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;   
  GPIO_InitStruct.Pull = GPIO_PULLUP;   
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(SCCB_SDA_PORT, &GPIO_InitStruct);
  
}

/*!
 * \fn     SCCB_SDA_IN
 * \brief  SDA输入配置
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void SCCB_SDA_IN(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;

  __HAL_RCC_GPIOB_CLK_ENABLE();
  
  GPIO_InitStruct.Pin = SCCB_SDA_PIN;     
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;   
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(SCCB_SDA_PORT, &GPIO_InitStruct);
}


//SCCB起始信号
//当时钟为高的时候,数据线的高到低,为SCCB起始信号
//在激活状态下,SDA和SCL均为低电平
/*!
 * \fn     SCCB_Start
 * \brief  SCCB起始信号
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void SCCB_Start(void)
{
  SCCB_SDA_H();     //数据线高电平    
  SCCB_SCL_H();     //在时钟线高的时候数据线由高至低
  delay_us(5);
  SCCB_SDA_L();
  delay_us(5);  
  SCCB_SCL_L();     //数据线恢复低电平，单操作函数必要   
}

//SCCB停止信号
//当时钟为高的时候,数据线的低到高,为SCCB停止信号
//空闲状况下,SDA,SCL均为高电平
/*!
 * \fn     SCCB_Stop
 * \brief  SCCB停止信号
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void SCCB_Stop(void)
{
  SCCB_SDA_L();
  delay_us(5);  
  SCCB_SCL_H(); 
  delay_us(5); 
  SCCB_SDA_H(); 
  delay_us(5);
} 


//产生NA信号
/*!
 * \fn     SCCB_No_Ack
 * \brief  产生NA信号
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void SCCB_No_Ack(void)
{
  delay_us(5);
  SCCB_SDA_H(); 
  SCCB_SCL_H(); 
  delay_us(5);
  SCCB_SCL_L(); 
  delay_us(5);
  SCCB_SDA_L(); 
  delay_us(5);
}

//SCCB,写入一个字节
//返回值:0,成功;1,失败. 
/*!
 * \fn     SCCB_WR_Byte
 * \brief  写入一个字节
 *          
 * \param  [in] unsigned char dat   #
 * 
 * \retval unsigned char
 */
unsigned char SCCB_WR_Byte(unsigned char dat)
{
  unsigned char j,res;  
  for(j=0;j<8;j++) //循环8次发送数据
  {
    if(dat&0x80)SCCB_SDA_H(); 
    else SCCB_SDA_L();
    dat<<=1;
    delay_us(5);
    SCCB_SCL_H(); 
    delay_us(5);
    SCCB_SCL_L();     
  }    
  SCCB_SDA_IN();  //设置SDA为输入 
  delay_us(5);
  SCCB_SCL_H();   //接收第九位,以判断是否发送成功
  delay_us(5);
  if(SCCB_READ_SDA()) res=1;  //SDA=1发送失败，返回1
  else res=0;         //SDA=0发送成功，返回0
  SCCB_SCL_L();   
  SCCB_SDA_OUT();  //设置SDA为输出    
  return res;  
}


//SCCB 读取一个字节
//在SCL的上升沿,数据锁存
//返回值:读到的数据
/*!
 * \fn     SCCB_RD_Byte
 * \brief  读取一个字节
 *          
 * \param  [in] void   #
 * 
 * \retval unsigned char
 */
unsigned char SCCB_RD_Byte(void)
{
  unsigned char temp=0,j;    
  SCCB_SDA_IN();  //设置SDA为输入  
  for(j=8;j>0;j--)  //循环8次接收数据
  {          
    delay_us(5);
    SCCB_SCL_H();
    temp=temp<<1;
    if(SCCB_READ_SDA())temp++;   
    delay_us(5);
    SCCB_SCL_L();
  } 
  SCCB_SDA_OUT();  //设置SDA为输出    
  return temp;
}   

//写寄存器
//返回值:0,成功;1,失败.
/*!
 * \fn     SCCB_WR_Reg
 * \brief  写寄存器
 *          
 * \param  [in] unsigned char reg    #
 * \param  [in] unsigned char data   #
 * 
 * \retval unsigned char
 */
unsigned char SCCB_WR_Reg(unsigned char reg,unsigned char data)
{
  unsigned char res=0;
  SCCB_Start();      //启动SCCB传输
  if(SCCB_WR_Byte(SCCB_ID))res=1; //写器件ID   
  delay_us(5);
  if(SCCB_WR_Byte(reg))res=1;  //写寄存器地址   
  delay_us(5);
  if(SCCB_WR_Byte(data))res=1;  //写数据  
  SCCB_Stop();   
  return res;
}     


//读寄存器
//返回值:读到的寄存器值
/*!
 * \fn     SCCB_RD_Reg
 * \brief  读寄存器
 *          
 * \param  [in] unsigned char reg   #
 * 
 * \retval unsigned char
 */
unsigned char SCCB_RD_Reg(unsigned char reg)
{
  unsigned char val=0;
  SCCB_Start();     //启动SCCB传输
  SCCB_WR_Byte(SCCB_ID);  //写器件ID   
  delay_us(5);  
  SCCB_WR_Byte(reg);   //写寄存器地址   
  delay_us(5);   
  SCCB_Stop();   
  delay_us(5);    
  //设置寄存器地址后，才是读
  SCCB_Start();
  SCCB_WR_Byte(SCCB_ID|0X01); //发送读命令   
  delay_us(5);
  val=SCCB_RD_Byte();    //读取数据
  SCCB_No_Ack();
  SCCB_Stop();
  return val;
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




