/*!
 ***************************************************************************************
 *
 *  Copyright ? 2017-2018 yifneg. All Rights Reserved.
 *
 * \file      Esp8266Deal.c
 * \author    yifeng
 * \version   1.0
 * \date      2025年11月3日
 * \brief     ESP8266处理文件
 *
 *--------------------------------------------------------------------------------------
 * \attention
 *
 *
 ***************************************************************************************
 */

/*****************************************************************************************
 change history: 
    1.date  : 2025年11月3日
      author: yifeng
      change: create file

*****************************************************************************************/


/*========================================================================================
                                 本源程序包括的头文件                                     
建议：包含本项目的文件使用 #include "文件名.扩展名"，                                   
      包含系统库的文件使用 #include <文件名.扩展名> 。                                    
========================================================================================*/
#include "Esp8266Deal.h"
#include <string.h>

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


unsigned char  USART_RX_BUF[USART_REC_LEN];
unsigned int USART_RX_STA;
unsigned int USART_RX_STA_BAK;



/*=======================================================================================
                             本源程序文件内部使用的局部变量定义                          
=======================================================================================*/




/*
*****************************************************************************************
                            　       程序指令代码清单
*****************************************************************************************
*/



/*!
 * \fn     Esp8266Deal_Init
 * \brief  ESP8266初始化
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void Esp8266Deal_Init(void)
{
  // 清除缓存
  memset(USART_RX_BUF, 0, USART_REC_LEN);
  USART_RX_STA = 0;
}



/*!
 * \fn     Esp8266Deal_TransparentMode
 * \brief  透传模式
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
unsigned char Esp8266Deal_TransparentMode(void)
{
#if 0
  delay_ms(500);
//  printf("AT+RST"); 
//  delay_ms(500);
  //printf("AT+CWJAP=\"yifeng\",\"1234567890\"\r\n"); 
  delay_ms(100);
  printf("AT+CIPMUX=0\r\n");  // 0：单连接，1：多连接
  delay_ms(100);
  printf("AT+CIPSTART=\"TCP\",\"192.168.50.85\",4508\r\n"); 
  delay_ms(100);
  printf("AT+CIPMODE=1\r\n"); 
  delay_ms(100);
  printf("AT+CIPSEND\r\n"); 
  delay_ms(100);
#endif

//  if(Esp8266_send_cmd("AT+RST","OK") == 0) //DHCP服务器关闭(仅AP模式有效) 
//  {
//    return 0;
//  }
//  delay_ms(50);
  
//  if(Esp8266_send_cmd("AT+CWJAP=\"yifeng\",\"1234567890\"","WIFI GOT IP") == 0)
//  {
//    return 0;
//  }
//  delay_ms(50);

  unsigned int waittime = 200;

  while(--waittime) //等待倒计时
  {
    if(Esp8266_WaitRecive() == REV_OK)       //如果收到数据
    {
      if(strstr((const char *)USART_RX_BUF, "WIFI GOT IP") != NULL)  //如果检索到关键词
      {
        Esp8266_Clear();         //清空缓存
        
        break;
      }
    }
   
    delay_ms(10);
  }

  
  if(Esp8266_send_cmd("AT+CIPMUX=0","OK") == 1)   //0：单连接，1：多连接
  {
    return 0;
  }
  delay_ms(1);
  
  if(Esp8266_send_cmd("AT+CIPSTART=\"TCP\",\"192.168.50.85\",4508","CONNECT") == 1)
  {
    return 0;
  }
  delay_ms(10);
  
  if(Esp8266_send_cmd("AT+CIPMODE=1","OK") == 1)      //传输模式为：透传
  {
    return 0;
  }
  delay_ms(1);

  if(Esp8266_send_cmd("AT+CIPSEND","OK") == 1)    // 进入透传
  {
    return 0;
  }
  delay_ms(1);

  return 1;
}


/*!
 * \fn     Esp8266_WaitRecive
 * \brief  等待接收完成
 *          
 * \param  [in] unsigned char *cmd        #
 * \param  [in] unsigned char *ack        #
 * \param  [in] unsigned int waittime   #
 * 
 * \retval unsigned char
 */
unsigned char Esp8266_WaitRecive(void)
{
  if(USART_RX_STA == 0)        //如果接收计数为0 则说明没有处于接收数据中，所以直接跳出，结束函数
    return REV_WAIT;
   
  if(USART_RX_STA == USART_RX_STA_BAK)    //如果上一次的值和这次相同，则说明接收完毕
  {
    USART_RX_STA = 0;       //清0接收计数
     
    return REV_OK;        //返回接收完成标志
  }
   
  USART_RX_STA_BAK = USART_RX_STA;     //置为相同
  
  return REV_WAIT;        //返回接收未完成标志
}

/*!
 * \fn     ESP8266_Clear
 * \brief  清空缓存
 *          
 * \param  [in] unsigned char *cmd        #
 * \param  [in] unsigned char *ack        #
 * \param  [in] unsigned int waittime   #
 * 
 * \retval unsigned char
 */
void Esp8266_Clear(void)
{
  memset(USART_RX_BUF, 0, sizeof(USART_REC_LEN));
  USART_RX_STA = 0;
}


/*!
 * \fn     Esp8266_send_cmd
 * \brief  发送命令
 *          
 * \param  [in] unsigned char *cmd        #
 * \param  [in] unsigned char *ack        #
 * \param  [in] unsigned int waittime   #
 * 
 * \retval unsigned char
 */
unsigned char Esp8266_send_cmd(unsigned char *cmd,unsigned char *ack)
{
  unsigned int waittime = 200;
  
  Esp8266_Clear();         //清空缓存
  printf("%s\r\n",cmd); //发送命令
  
  while(--waittime) //等待倒计时
  {
    if(Esp8266_WaitRecive() == REV_OK)       //如果收到数据
    {
      if(strstr((const char *)USART_RX_BUF, ack) != NULL)  //如果检索到关键词
      {
        Esp8266_Clear();         //清空缓存
        
        return 0;
      }
    }
   
    delay_ms(10);
  }
  
  return 1;
} 



/*!
 * \fn     Esp8266_check_cmd
 * \brief  检查字符串
 *          
 * \param  [in] unsigned char *str   #
 * 
 * \retval unsigned char*
 */
unsigned char* Esp8266_check_cmd(unsigned char *str)
{
  
  char *strx=0;
  if(USART_RX_STA&0X8000)  //接收到一次数据了
  { 
    USART_RX_BUF[USART_RX_STA&0X7FFF]=0;//添加结束符
    strx=strstr((const char*)USART_RX_BUF,(const char*)str);
  } 
  return (unsigned char*)strx;
}




/*!
 * \fn     Esp8266_Rx_IRQHandle
 * \brief  接收中断函数
 *          
 * \param  [in] char data   #
 * 
 * \retval void
 */
void Esp8266_Rx_IRQHandle(char data)
{
  if(USART_RX_STA >= sizeof(USART_RX_BUF)) 
    USART_RX_STA = 0; //防止串口被刷爆

  USART_RX_BUF[USART_RX_STA++] = data;
}


//ESP8266退出透传模式
//返回值:0,退出成功;
//       1,退出失败
unsigned char Esp8266_quit_trans(void)
{
 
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




