/*!
 ***************************************************************************************
 *
 *  Copyright ? 2017-2018 yifneg. All Rights Reserved.
 *
 * \file      Ov2640Deal.c
 * \author    yifeng
 * \version   1.0
 * \date      2023年11月3日
 * \brief     Ov2640采集处理源程序
 *
 *--------------------------------------------------------------------------------------
 * \attention
 *
 *
 ***************************************************************************************
 */

/*****************************************************************************************
 change history: 
    1.date  : 2023年11月3日
      author: yifeng
      change: create file

*****************************************************************************************/


/*========================================================================================
                                 本源程序包括的头文件                                     
建议：包含本项目的文件使用 #include "文件名.扩展名"，                                   
      包含系统库的文件使用 #include <文件名.扩展名> 。                                    
========================================================================================*/
#include "Ov2640Deal.h"
#include "ov2640cfg.h"
#include "SccbDeal.h"
#include <stdio.h>
#include "usart.h"
#include "Timer.h"
#include "Datamath.h"
#include "FlashDeal.h"
#include "Esp8266Deal.h"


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
unsigned char ov2640_framebuf[40*1024];
unsigned char ov2640_len[4]; 

OV2640Stru gstvOv2640;

OV2640Bits gbitOv2640;


/*=======================================================================================
                             本源程序文件内部使用的局部变量定义                          
=======================================================================================*/

unsigned char tempdata = 0;


/*
*****************************************************************************************
                            　       程序指令代码清单
*****************************************************************************************
*/


/*!
 * \fn     Ov2640Deal_Init
 * \brief  OV2640相关IO初始化
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
unsigned char Ov2640Deal_Init(void)
{
  unsigned short i=0;
  unsigned short reg;
  
  GPIO_InitTypeDef GPIO_InitStruct;
  
  ///< 打开GPIO外设时钟门控
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();

  
  // POWER
  GPIO_InitStruct.Pin = cOv2640PowerPin;     
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;   
  HAL_GPIO_Init(cOv2640PowerPort, &GPIO_InitStruct);
  HAL_GPIO_WritePin(cOv2640PowerPort, cOv2640PowerPin, GPIO_PIN_RESET);
  
  // PCLK
  GPIO_InitStruct.Pin = cOv2640PclkPin;     
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;   
  GPIO_InitStruct.Pull = GPIO_PULLUP;   
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(cOv2640PclkPort, &GPIO_InitStruct);

  // PWDN
  GPIO_InitStruct.Pin = cOv2640PwdnPin;     
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;   
  HAL_GPIO_Init(cOv2640PwdnPort, &GPIO_InitStruct);

  // DATA
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7;     
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;   
  GPIO_InitStruct.Pull = GPIO_PULLUP;   
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(cOv2640DataPort, &GPIO_InitStruct);
  

  // VSYNC
  GPIO_InitStruct.Pin = cOv2640VsyncPin;     
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;   
  GPIO_InitStruct.Pull = GPIO_PULLUP;   
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(cOv2640VsyncPort, &GPIO_InitStruct);
  
  // HREF
  GPIO_InitStruct.Pin = cOv2640HpefPin;     
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;   
  GPIO_InitStruct.Pull = GPIO_PULLUP;   
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(cOv2640HpefPort, &GPIO_InitStruct);
  
  // RST
  GPIO_InitStruct.Pin = cOv2640RstPin;     
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;   
  HAL_GPIO_Init(cOv2640RstPort, &GPIO_InitStruct);

  //printf("Init Gpio!\n");
  //POWER ON  OV2640_PWDN=0;  硬件接地了
  OV_PWDN_L();
  HAL_Delay(5);
  OV_RST_L();    //复位OV2640
  HAL_Delay(5);
  OV_RST_H();    //结束复位 
  SCCBDeal_Init();          //初始化SCCB 的IO口  
  SCCB_WR_Reg(OV2640_DSP_RA_DLMT, 0x01); //操作sensor寄存器
  SCCB_WR_Reg(OV2640_SENSOR_COM7, 0x80); //软复位OV2640
  HAL_Delay(10); 
  reg=SCCB_RD_Reg(OV2640_SENSOR_MIDH); //读取厂家ID 高八位
  reg<<=8;
  reg|=SCCB_RD_Reg(OV2640_SENSOR_MIDL); //读取厂家ID 低八位
  //printf("SCCB_RD_Reg MID:%d\r\n",reg);
  if(reg!=OV2640_MID)
  {
    //printf("MID:%d\r\n",reg);
    return 1;
  }

  reg=SCCB_RD_Reg(OV2640_SENSOR_PIDH); //读取厂家ID 高八位
  reg<<=8;
  reg|=SCCB_RD_Reg(OV2640_SENSOR_PIDL); //读取厂家ID 低八位
  //printf("SCCB_RD_Reg HID:%d\r\n",reg);
  if(reg!=OV2640_PID)
  {
    //printf("HID:%d\r\n",reg);
    return 2;
  }   

  //printf("Config ov2640!\n");
  //初始化 OV2640,采用SXGA分辨率(1600*1200)  
  for(i=0;i<sizeof(ov2640_svga_init_reg_tbl)/2;i++)
  {
    SCCB_WR_Reg(ov2640_svga_init_reg_tbl[i][0],ov2640_svga_init_reg_tbl[i][1]);
  } 
  
  OV2640_JPEG_Mode();       //切换为JPEG模式 
  OV2640_OutSize_Set(OV2640_JPEG_WIDTH,OV2640_JPEG_HEIGHT); 
  OV2640_Speed_Ctrl();

  //printf("Ov2640 Init oK!\n");
  

  gbitOv2640.InitOk = SET;
  
  return 0x00;  //ok
}



/*!
 * \fn     Ov2640PowerDownMode
 * \brief  掉电模式
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void Ov2640PowerDownMode(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;
  
  ///< 打开GPIO外设时钟门控
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  
  // PWDN
  GPIO_InitStruct.Pin = cOv2640PwdnPin;     
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;  
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(cOv2640PwdnPort, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = cOv2640RstPin;     
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG; 
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(cOv2640RstPort, &GPIO_InitStruct);
}

/*!
 * \fn     Ov2640Deal_Manage
 * \brief  OV2640管理
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void Ov2640Deal_Manage(void)
{
  unsigned char Step;
  unsigned char ret = 0;
  unsigned int  c = 0;
  unsigned int  Len=0;

  OV2640Stru  *pOv2640;

  pOv2640 = &gstvOv2640;

  if(gbitOv2640.StartFlg == RESET)
    return ;
  
  Step = pOv2640->Step;
  
  switch(Step)
  {
    case 0:
    {
      ////printf("ov2640 start!\n");
      Ov2640Deal_Init(); 
      
      if(gbitOv2640.InitOk == SET)  // 初始化成功
      {
        Step++;
        pOv2640->StepDelay = TimerGet1msInc();

        gbitOv2640.CatchJpg  = RESET;
      }
      else
      {
        Step = 88;
      }
 
      break;
    }
    case 1:
    {
      if(TimerGet1msSubb(pOv2640->StepDelay, 10))
      {
        Step++;
        pOv2640->StepDelay = TimerGet1msInc();
      }
      break;
    }
    case 2:
    {
      if(TimerGet1msSubb(pOv2640->StepDelay, 1000))
      {
        if(gbitOv2640.CatchJpg == RESET)    // 超时，放弃
        {
          Step = 88;
        }
      }
      else
      {
        if(OV2640_VSYNC())   //等待帧信号
        {
          //JPG拍照
          OV2640_Jpg_Photo(); 
        } 
        
        if(gbitOv2640.CatchJpg == SET)
        {
          Step++;
          pOv2640->StepDelay = TimerGet1msInc();
          //printf("ov2640 Catch Jpg End!\n");
        }
      }
      break;
    }
    case 3:  // ESP8266
    {
      if(Esp8266Deal_TransparentMode() == 0)
      {
        Step = 5;
        pOv2640->StepDelay = TimerGet1msInc();
      }
      else
      {
        Step++;
        pOv2640->StepDelay = TimerGet1msInc();
      }
      break;
    }
    case 4:
    {
      BSP_Flash_Read(ov2640_len, 4, ADDR_FLASH_PAGE_96);
      for(c = 0; c < 4; c++)      //发送报文长度
      {
        UART_SendByte(ov2640_len[c]);
      }
      
      Len |= (unsigned int)ov2640_len[0] << 24;
      Len |= (unsigned int)ov2640_len[1] << 16;
      Len |= (unsigned int)ov2640_len[2] << 8;
      Len |= (unsigned int)ov2640_len[3];
      MemClearSram2(ov2640_framebuf, 40*1024);
      BSP_Flash_Read(ov2640_framebuf, Len, ADDR_FLASH_PAGE_97);
      for(c = 0; c < Len; c++)
      {
        UART_SendByte(ov2640_framebuf[c]);  
      }
      
      /* 发送数据 */
      Step++;
      pOv2640->StepDelay = TimerGet1msInc();
      break;
    }
    case 5:
    {
      if(TimerGet1msSubb(pOv2640->StepDelay, 10))
      {
        Ov2640PowerDownMode();   // 10毫秒后进入低功耗

        /* 擦除存储数据区域 */
        BSP_Flash_Erase_Area(ADDR_FLASH_PAGE_96, ADDR_FLASH_PAGE_127);
        
        Step++;
        pOv2640->StepDelay = TimerGet1msInc();
      }
      break; 
    }
    default:
    {
      gbitOv2640.InitOk = RESET;
      gbitOv2640.CatchJpg = RESET;
     
      gbitOv2640.Finished =  RESET;

      gbitOv2640.StartFlg = RESET;

      gbitOv2640.CatchNow = RESET;
      break;
    }
  }

  pOv2640->Step = Step;
}



/*!
 * \fn     Ov2640DealClearSram
 * \brief  清除内存
 *          
 * \param  [in] void   #
 * 
 * \retval void O
 */
 void Ov2640DealClearSram(void)
 {
   MemClearSram(&gbitOv2640, sizeof(OV2640Bits));
   MemClearSram2(&gstvOv2640, sizeof(OV2640Stru));

   MemClearSram2(&ov2640_framebuf[0], 40*1024);
 }


/*!
 * \fn     Ov2640StartRunTask
 * \brief  启动捕捉
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void Ov2640StartRunTask(void)
{
  if(gbitOv2640.CatchNow == RESET)
  {
    Ov2640DealClearSram();
    gbitOv2640.StartFlg = SET;
    gstvOv2640.Step = 0;
    gstvOv2640.StepDelay = TimerGet1msInc();
    gbitOv2640.Finished = SET;
 
    gbitOv2640.CatchNow = SET; 
  }
}


/*!
 * \fn     UART_SendByte
 * \brief  发送一个字节的函数
 *          
 * \param  [in] uint8_t byte   #
 * 
 * \retval void
 */
void UART_SendByte(uint8_t byte) 
{  
  HAL_StatusTypeDef status = HAL_OK;  
  uint8_t txData = byte; // 要发送的数据  

  // 发送数据  
  status = HAL_UART_Transmit(&huart1, &txData, 1, HAL_MAX_DELAY);  
  // 检查发送是否成功  
  if (status != HAL_OK) 
  {  
    // 处理错误  
    Error_Handler(); // 一个自定义的错误处理函数  
  }  
}  
  


/*!
 * \fn     OV2640_Jpg_Photo
 * \brief  OV2640拍照jpg图片
 *          
 * 
 * \retval unsigned char
 */
unsigned char OV2640_Jpg_Photo(void)
{
  unsigned char res=0;
  unsigned int  i=0,t=0,j=0,c=0;
  unsigned int  jpeglen=0;
  unsigned char *pbuf;
  unsigned int  Len=0;
  unsigned char s[4];
    
  for(i=0;i<2;i++)  //丢弃10帧，等待OV2640自动调节好（曝光白平衡之类的）
  {
    while(OV2640_VSYNC()==1);  
    while(OV2640_VSYNC()==0);   
  }  
  
  while(OV2640_VSYNC()==1) //开始采集jpeg数据
  {
    while(OV2640_HREF())
    { 
      while(OV2640_PCLK()==0); 
      ov2640_framebuf[jpeglen] = (unsigned char)OV2640_DATA();
      while(OV2640_PCLK()==1);
      jpeglen++;
    } 
  }  
  pbuf = (unsigned char *)&ov2640_framebuf[0];
  for(i=0;i<jpeglen;i++)//查找0XFF,0XD8
  {
    if((pbuf[i]==0XFF)&&(pbuf[i+1]==0XD8))//记录帧头位置
    {
      t=i;
    }
    if((pbuf[i]==0XFF)&&(pbuf[i+1]==0XD9))//记录帧尾位置
    {
      j=i+1;
      break;
    }
  }
  Len=j-t+1;
  if(i==jpeglen)
  {
    res=1;//没找到0XFF,0XD8
  }
  else  //找到了
  {
    pbuf+=t;//偏移到0XFF,0XD8处
    s[0]=(unsigned char)(((Len)&0xff000000)>>24);
    s[1]=(unsigned char)(((Len)&0xff0000)>>16);
    s[2]=(unsigned char)(((Len)&0xff00)>>8);
    s[3]=(unsigned char)((Len)&0xff);

//    HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_12);
    /*
    for(c = 0; c < 4; c++)      //发送报文长度
    {
      UART_SendByte(s[c]);
    }
    
    for(c = 0; c < Len; c++)
    {
      UART_SendByte(*pbuf++);  
    }
    pbuf -= Len;
    */
//    HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_12);

    /* 把数据存到FLASH里 */
    BSP_Flash_Program(ADDR_FLASH_PAGE_96, s, 4);  // 长度
    BSP_Flash_Program(ADDR_FLASH_PAGE_97, pbuf, Len);  // 数据
    

    gbitOv2640.CatchJpg = SET;

    /* 把数据保存到FLASH */

  }
  
  return res;
}  



/*!
 * \fn     OV2640_Test
 * \brief  OV2640拍照测试
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void OV2640_Test(void)
{
  while(1)
  {
    while(Ov2640Deal_Init())  //初始化OV2640
    {
      //printf("OV2640 错误!\r\n");
      delay_ms(200);
    }
    
    delay_ms(1500);
    OV2640_JPEG_Mode();  //切换为JPEG模式 
    OV2640_OutSize_Set(OV2640_JPEG_WIDTH,OV2640_JPEG_HEIGHT); 
    OV2640_Speed_Ctrl(); 
    
    while(1)
    {
      while(OV2640_VSYNC())  //等待帧信号
      {
        //JPG拍照
        OV2640_Jpg_Photo(); 
      } 
    } 
  
  } 
}



/*!
 * \fn     OV2640OpenPower
 * \brief  打开OV2640电源
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void OV2640OpenPower(void)
{
  OV_POWER_L();
}


/*!
 * \fn     OV2640ClosePower
 * \brief  关闭OV2640电源
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void OV2640ClosePower(void)
{
  OV_POWER_H();
}



//OV2640速度控制
//根据LCD分辨率的不同，设置不同的参数
/*!
 * \fn     OV2640_Speed_Ctrl
 * \brief  OV2640速度控制
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
//  2.8寸LCD     clkdiv=1;    pclkdiv=28;
//  3.5寸LCD     clkdiv=3;    pclkdiv=15;
//  4.3/7寸LCD   clkdiv=15;   pclkdiv=4;
void OV2640_Speed_Ctrl(void)
{
  //SCCB_WR_Reg(0XD3,0X14);
  //0X30:48MHz/48 = 1MHz;
  //0X18:48MHz/24 = 2MHz;
  //0X14:48MHz/20 = 2.4MHz;
  //0X0F:48MHz/16 = 3MHz;
  //0X0C:48MHz/12 = 4MHz 
  unsigned char clkdiv,pclkdiv;   //时钟分频系数和PCLK分频系数
  clkdiv=0x08;
  pclkdiv=0x7F;
  SCCB_WR_Reg(0XFF, 0X00);  
  SCCB_WR_Reg(0XD3, pclkdiv); //设置PCLK分频
  SCCB_WR_Reg(0XFF, 0X01);
  SCCB_WR_Reg(0X11, clkdiv); //设置CLK分频 
}


/*!
 * \fn     OV2640_JPEG_Mode
 * \brief  OV2640切换为JPEG模式
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void OV2640_JPEG_Mode(void) 
{
  unsigned short i=0;
  //设置:YUV422格式
  for(i=0;i<(sizeof(ov2640_yuv422_reg_tbl)/2);i++)
  {
    SCCB_WR_Reg(ov2640_yuv422_reg_tbl[i][0],ov2640_yuv422_reg_tbl[i][1]); 
  } 
  //设置:输出JPEG数据
  for(i=0;i<(sizeof(ov2640_jpeg_reg_tbl)/2);i++)
  {
    SCCB_WR_Reg(ov2640_jpeg_reg_tbl[i][0],ov2640_jpeg_reg_tbl[i][1]);  
  }  
}


/*!
 * \fn     OV2640_RGB565_Mode
 * \brief  OV2640切换为RGB565模式
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void OV2640_RGB565_Mode(void) 
{
  unsigned short i=0;
  //设置:RGB565输出
  for(i=0;i<(sizeof(ov2640_rgb565_reg_tbl)/2);i++)
  {
    SCCB_WR_Reg(ov2640_rgb565_reg_tbl[i][0],ov2640_rgb565_reg_tbl[i][1]); 
  } 
} 


//自动曝光设置参数表,支持5个等级
const static unsigned char OV2640_AUTOEXPOSURE_LEVEL[5][8]=
{
  {
   0xFF,0x01,
   0x24,0x20,
   0x25,0x18,
   0x26,0x60,
  },
  {
   0xFF,0x01,
   0x24,0x34,
   0x25,0x1c,
   0x26,0x00,
  },
  {
   0xFF,0x01, 
   0x24,0x3e, 
   0x25,0x38,
   0x26,0x81,
  },
  {
   0xFF,0x01,
   0x24,0x48,
   0x25,0x40,
   0x26,0x81,
  },
  {
   0xFF,0x01, 
   0x24,0x58, 
   0x25,0x50, 
   0x26,0x92, 
  },
}; 


/*!
 * \fn     OV2640_Auto_Exposure
 * \brief  OV2640自动曝光等级设置
 *         level:0~4
 * \param  [in] unsigned char level   #
 * 
 * \retval void
 */
void OV2640_Auto_Exposure(unsigned char level)
{  
  unsigned char i;
  unsigned char *p=(unsigned char*)OV2640_AUTOEXPOSURE_LEVEL[level];
  for(i=0;i<4;i++)
  { 
    SCCB_WR_Reg(p[i*2],p[i*2+1]); 
  } 
}  


/*!
 * \fn     OV2640_Light_Mode
 * \brief  白平衡设置
 *         0:自动
           1:太阳sunny
           2,阴天cloudy
           3,办公室office
           4,家里home
 * \param  [in] unsigned char mode   #
 * 
 * \retval void
 */
void OV2640_Light_Mode(unsigned char mode)
{
  unsigned char regccval=0X5E;//Sunny 
  unsigned char regcdval=0X41;
  unsigned char regceval=0X54;
  switch(mode)
  { 
   case 0://auto 
     SCCB_WR_Reg(0XFF,0X00);  
     SCCB_WR_Reg(0XC7,0X00);//AWB ON 
     return;   
   case 2://cloudy
     regccval=0X65;
     regcdval=0X41;
     regceval=0X4F;
     break; 
   case 3://office
     regccval=0X52;
     regcdval=0X41;
     regceval=0X66;
     break; 
   case 4://home
     regccval=0X42;
     regcdval=0X3F;
     regceval=0X71;
     break; 
  }
  
  SCCB_WR_Reg(0XFF,0X00);  
  SCCB_WR_Reg(0XC7,0X40); //AWB OFF 
  SCCB_WR_Reg(0XCC,regccval); 
  SCCB_WR_Reg(0XCD,regcdval); 
  SCCB_WR_Reg(0XCE,regceval);  
}


//色度设置
//0:-2
//1:-1
//2,0
//3,+1
//4,+2
/*!
 * \fn     OV2640_Color_Saturation
 * \brief  色度设置
 *          
 * \param  [in] unsigned char sat   #
 * 
 * \retval void
 */
void OV2640_Color_Saturation(unsigned char sat)
{ 
  unsigned char reg7dval=((sat+2)<<4)|0X08;
  SCCB_WR_Reg(0XFF,0X00);  
  SCCB_WR_Reg(0X7C,0X00);  
  SCCB_WR_Reg(0X7D,0X02);    
  SCCB_WR_Reg(0X7C,0X03);   
  SCCB_WR_Reg(0X7D,reg7dval);   
  SCCB_WR_Reg(0X7D,reg7dval);   
}


//亮度设置
//0:(0X00)-2
//1:(0X10)-1
//2,(0X20) 0
//3,(0X30)+1
//4,(0X40)+2
/*!
 * \fn     OV2640_Brightness
 * \brief  亮度设置
 *          
 * \param  [in] unsigned char bright   #
 * 
 * \retval void
 */
void OV2640_Brightness(unsigned char bright)
{
  SCCB_WR_Reg(0xff, 0x00);
  SCCB_WR_Reg(0x7c, 0x00);
  SCCB_WR_Reg(0x7d, 0x04);
  SCCB_WR_Reg(0x7c, 0x09);
  SCCB_WR_Reg(0x7d, bright<<4); 
  SCCB_WR_Reg(0x7d, 0x00); 
}

//对比度设置
//0:-2
//1:-1
//2,0
//3,+1
//4,+2
/*!
 * \fn     OV2640_Contrast
 * \brief  对比度设置
 *          
 * \param  [in] unsigned char contrast   #
 * 
 * \retval void
 */
void OV2640_Contrast(unsigned char contrast)
{
  unsigned char reg7d0val=0X20;//默认为普通模式
  unsigned char reg7d1val=0X20;
  switch(contrast)
  {
    case 0://-2
      reg7d0val=0X18;    
      reg7d1val=0X34;    
      break; 
    case 1://-1
      reg7d0val=0X1C;    
      reg7d1val=0X2A;    
      break; 
    case 3://1
      reg7d0val=0X24;    
      reg7d1val=0X16;    
      break; 
    case 4://2
      reg7d0val=0X28;    
      reg7d1val=0X0C;    
      break; 
  }
  SCCB_WR_Reg(0xff,0x00);
  SCCB_WR_Reg(0x7c,0x00);
  SCCB_WR_Reg(0x7d,0x04);
  SCCB_WR_Reg(0x7c,0x07);
  SCCB_WR_Reg(0x7d,0x20);
  SCCB_WR_Reg(0x7d,reg7d0val);
  SCCB_WR_Reg(0x7d,reg7d1val);
  SCCB_WR_Reg(0x7d,0x06);
}

//特效设置
//0:普通模式    
//1,负片
//2,黑白   
//3,偏红色
//4,偏绿色
//5,偏蓝色
//6,复古     
/*!
 * \fn     OV2640_Special_Effects
 * \brief  特效设置
 *          
 * \param  [in] unsigned char eft   #
 * 
 * \retval void
 */
void OV2640_Special_Effects(unsigned char eft)
{
  unsigned char reg7d0val=0X00;//默认为普通模式
  unsigned char reg7d1val=0X80;
  unsigned char reg7d2val=0X80; 
  switch(eft)
  {
    case 1://负片
      reg7d0val=0X40; 
      break; 
    case 2://黑白
      reg7d0val=0X18; 
      break;  
    case 3://偏红色
      reg7d0val=0X18; 
      reg7d1val=0X40;
      reg7d2val=0XC0; 
      break; 
    case 4://偏绿色
      reg7d0val=0X18; 
      reg7d1val=0X40;
      reg7d2val=0X40; 
      break; 
    case 5://偏蓝色
      reg7d0val=0X18; 
      reg7d1val=0XA0;
      reg7d2val=0X40; 
      break; 
    case 6://复古
      reg7d0val=0X18; 
      reg7d1val=0X40;
      reg7d2val=0XA6; 
      break;  
  }
  SCCB_WR_Reg(0xff,0x00);
  SCCB_WR_Reg(0x7c,0x00);
  SCCB_WR_Reg(0x7d,reg7d0val);
  SCCB_WR_Reg(0x7c,0x05);
  SCCB_WR_Reg(0x7d,reg7d1val);
  SCCB_WR_Reg(0x7d,reg7d2val); 
}


//彩条测试
//sw:0,关闭彩条
//   1,开启彩条(注意OV2640的彩条是叠加在图像上面的)
/*!
 * \fn     OV2640_Color_Bar
 * \brief  彩条测试
 *          
 * \param  [in] unsigned char sw   #
 * 
 * \retval void
 */
void OV2640_Color_Bar(unsigned char sw)
{
  unsigned char reg;
  SCCB_WR_Reg(0XFF,0X01);
  reg=SCCB_RD_Reg(0X12);
  reg&=~(1<<1);
  if(sw)reg|=1<<1; 
  SCCB_WR_Reg(0X12,reg);
}


//设置传感器输出窗口 
//sx,sy,起始地址
//width,height:宽度(对应:horizontal)和高度(对应:vertical)
/*!
 * \fn     OV2640_Window_Set
 * \brief  设置传感器输出窗口
 *          
 * \param  [in] unsigned short sx       #
 * \param  [in] unsigned short sy       #
 * \param  [in] unsigned short width    #
 * \param  [in] unsigned short height   #
 * 
 * \retval void
 */
void OV2640_Window_Set(unsigned short sx,unsigned short sy,unsigned short width,unsigned short height)
{
  unsigned short endx;
  unsigned short endy;
  unsigned char temp; 
  endx=sx+width/2; //V*2
  endy=sy+height/2;
  
  SCCB_WR_Reg(0XFF,0X01);   
  temp=SCCB_RD_Reg(0X03);    //读取Vref之前的值
  temp&=0XF0;
  temp|=((endy&0X03)<<2)|(sy&0X03);
  SCCB_WR_Reg(0X03,temp);    //设置Vref的start和end的最低2位
  SCCB_WR_Reg(0X19,sy>>2);   //设置Vref的start高8位
  SCCB_WR_Reg(0X1A,endy>>2);   //设置Vref的end的高8位
  
  temp=SCCB_RD_Reg(0X32);    //读取Href之前的值
  temp&=0XC0;
  temp|=((endx&0X07)<<3)|(sx&0X07);
  SCCB_WR_Reg(0X32,temp);    //设置Href的start和end的最低3位
  SCCB_WR_Reg(0X17,sx>>3);   //设置Href的start高8位
  SCCB_WR_Reg(0X18,endx>>3);   //设置Href的end的高8位
}


//设置图像输出大小
//OV2640输出图像的大小(分辨率),完全由该函数确定
//width,height:宽度(对应:horizontal)和高度(对应:vertical),width和height必须是4的倍数
//返回值:0,设置成功
//    其他,设置失败
/*!
 * \fn     OV2640_OutSize_Set
 * \brief  设置图像输出大小
 *          
 * \param  [in] unsigned short width    #
 * \param  [in] unsigned short height   #
 * 
 * \retval unsigned char
 */
unsigned char OV2640_OutSize_Set(unsigned short width,unsigned short height)
{
  unsigned short outh;
  unsigned short outw;
  unsigned char temp; 
  if(width%4)return 1;
  if(height%4)return 2;
  outw=width/4;
  outh=height/4; 
  SCCB_WR_Reg(0XFF,0X00); 
  SCCB_WR_Reg(0XE0,0X04);   
  SCCB_WR_Reg(0X5A,outw&0XFF);  //设置OUTW的低八位
  SCCB_WR_Reg(0X5B,outh&0XFF);  //设置OUTH的低八位
  temp=(outw>>8)&0X03;
  temp|=(outh>>6)&0X04;
  SCCB_WR_Reg(0X5C,temp);    //设置OUTH/OUTW的高位 
  SCCB_WR_Reg(0XE0,0X00); 
  return 0;
}

//设置图像开窗大小
//由:OV2640_ImageSize_Set确定传感器输出分辨率从大小.
//该函数则在这个范围上面进行开窗,用于OV2640_OutSize_Set的输出
//注意:本函数的宽度和高度,必须大于等于OV2640_OutSize_Set函数的宽度和高度
//     OV2640_OutSize_Set设置的宽度和高度,根据本函数设置的宽度和高度,由DSP
//     自动计算缩放比例,输出给外部设备.
//width,height:宽度(对应:horizontal)和高度(对应:vertical),width和height必须是4的倍数
//返回值:0,设置成功
//    其他,设置失败
/*!
 * \fn     OV2640_ImageWin_Set
 * \brief  设置图像开窗大小
 *          
 * \param  [in] unsigned short offx     #
 * \param  [in] unsigned short offy     #
 * \param  [in] unsigned short width    #
 * \param  [in] unsigned short height   #
 * 
 * \retval unsigned char
 */
unsigned char OV2640_ImageWin_Set(unsigned short offx,unsigned short offy,unsigned short width,unsigned short height)
{
  unsigned short hsize;
  unsigned short vsize;
  unsigned char temp; 
  if(width%4)return 1;
  if(height%4)return 2;
  hsize=width/4;
  vsize=height/4;
  SCCB_WR_Reg(0XFF,0X00); 
  SCCB_WR_Reg(0XE0,0X04);     
  SCCB_WR_Reg(0X51,hsize&0XFF);  //设置H_SIZE的低八位
  SCCB_WR_Reg(0X52,vsize&0XFF);  //设置V_SIZE的低八位
  SCCB_WR_Reg(0X53,offx&0XFF);  //设置offx的低八位
  SCCB_WR_Reg(0X54,offy&0XFF);  //设置offy的低八位
  temp=(vsize>>1)&0X80;
  temp|=(offy>>4)&0X70;
  temp|=(hsize>>5)&0X08;
  temp|=(offx>>8)&0X07; 
  SCCB_WR_Reg(0X55,temp);    //设置H_SIZE/V_SIZE/OFFX,OFFY的高位
  SCCB_WR_Reg(0X57,(hsize>>2)&0X80); //设置H_SIZE/V_SIZE/OFFX,OFFY的高位
  SCCB_WR_Reg(0XE0,0X00); 
  return 0;
} 


//该函数设置图像尺寸大小,也就是所选格式的输出分辨率
//UXGA:1600*1200,SVGA:800*600,CIF:352*288
//width,height:图像宽度和图像高度
//返回值:0,设置成功
//    其他,设置失败
/*!
 * \fn     OV2640_ImageSize_Set
 * \brief  该函数设置图像尺寸大小,也就是所选格式的输出
           分辨率
 *          
 * \param  [in] unsigned short width    #
 * \param  [in] unsigned short height   #
 * 
 * \retval unsigned char
 */
unsigned char OV2640_ImageSize_Set(unsigned short width,unsigned short height)
{ 
  unsigned char temp; 
  SCCB_WR_Reg(0XFF,0X00);   
  SCCB_WR_Reg(0XE0,0X04);   
  SCCB_WR_Reg(0XC0,(width)>>3&0XFF);  //设置HSIZE的10:3位
  SCCB_WR_Reg(0XC1,(height)>>3&0XFF);  //设置VSIZE的10:3位
  temp=(width&0X07)<<3;
  temp|=height&0X07;
  temp|=(width>>4)&0X80; 
  SCCB_WR_Reg(0X8C,temp); 
  SCCB_WR_Reg(0XE0,0X00);     
  return 0;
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
