/*!
 ***************************************************************************************
 *
 *  Copyright ? 2017-2018 yifneg. All Rights Reserved.
 *
 * \file      OV2640Deal.h
 * \author    yifeng
 * \version   1.0
 * \date      2023年11月3日
 * \brief     OV2640采集处理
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


/*=======================================================================================
下面两条指令是本头文件条件编译的预处理指令，用于防止本头文件被其他文件重复引用。
=======================================================================================*/
#ifndef _Ov2640Deal_H_
#define _Ov2640Deal_H_



/*========================================================================================
                                 本源程序包括的头文件                                     
建议：包含本项目的文件使用 #include "文件名.扩展名"，                                   
      包含系统库的文件使用 #include <文件名.扩展名> 。                                    
========================================================================================*/
#include "Main.h"


/*=======================================================================================
下面这三条指令是用于区分编译系统为 C++ 或 C 的预处理指令。                               
"__cplusplus" 为 C++ 预处理器名字，这三条指令表明接在其下面的那些指令为 C 程序特征.      
=======================================================================================*/
#ifdef __cplusplus
extern "C" {
#endif


/*=======================================================================================
                               系统运行的各类字符化常数定义                             
=======================================================================================*/
/*---------------------------------------------------------------------------------------
为了做到较好的软件可移植性，推荐用户在编程时使用下面定义的数据类型大小
---------------------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------------------
的字符化常数定义：
----------------------------------------------------------------------------------------*/
#define OV2640_MID      0X7FA2
#define OV2640_PID      0X2642


#define OV2640_JPEG_WIDTH      320     //JPEG拍照的宽度	
#define OV2640_JPEG_HEIGHT     240     //JPEG拍照的高度


//当选择DSP地址(0XFF=0X00)时,OV2640的DSP寄存器地址映射表
#define OV2640_DSP_R_BYPASS     0x05
#define OV2640_DSP_Qs           0x44
#define OV2640_DSP_CTRL         0x50
#define OV2640_DSP_HSIZE1       0x51
#define OV2640_DSP_VSIZE1       0x52
#define OV2640_DSP_XOFFL        0x53
#define OV2640_DSP_YOFFL        0x54
#define OV2640_DSP_VHYX         0x55
#define OV2640_DSP_DPRP         0x56
#define OV2640_DSP_TEST         0x57
#define OV2640_DSP_ZMOW         0x5A
#define OV2640_DSP_ZMOH         0x5B
#define OV2640_DSP_ZMHH         0x5C
#define OV2640_DSP_BPADDR       0x7C
#define OV2640_DSP_BPDATA       0x7D
#define OV2640_DSP_CTRL2        0x86
#define OV2640_DSP_CTRL3        0x87
#define OV2640_DSP_SIZEL        0x8C
#define OV2640_DSP_HSIZE2       0xC0
#define OV2640_DSP_VSIZE2       0xC1
#define OV2640_DSP_CTRL0        0xC2
#define OV2640_DSP_CTRL1        0xC3
#define OV2640_DSP_R_DVP_SP     0xD3
#define OV2640_DSP_IMAGE_MODE   0xDA
#define OV2640_DSP_RESET        0xE0
#define OV2640_DSP_MS_SP        0xF0
#define OV2640_DSP_SS_ID        0x7F
#define OV2640_DSP_SS_CTRL      0xF8
#define OV2640_DSP_MC_BIST      0xF9
#define OV2640_DSP_MC_AL        0xFA
#define OV2640_DSP_MC_AH        0xFB
#define OV2640_DSP_MC_D         0xFC
#define OV2640_DSP_P_STATUS     0xFE
#define OV2640_DSP_RA_DLMT      0xFF 

//当选择传感器地址(0XFF=0X01)时,OV2640的DSP寄存器地址映射表
#define OV2640_SENSOR_GAIN       0x00
#define OV2640_SENSOR_COM1       0x03
#define OV2640_SENSOR_REG04      0x04
#define OV2640_SENSOR_REG08      0x08
#define OV2640_SENSOR_COM2       0x09
#define OV2640_SENSOR_PIDH       0x0A
#define OV2640_SENSOR_PIDL       0x0B
#define OV2640_SENSOR_COM3       0x0C
#define OV2640_SENSOR_COM4       0x0D
#define OV2640_SENSOR_AEC        0x10
#define OV2640_SENSOR_CLKRC      0x11
#define OV2640_SENSOR_COM7       0x12
#define OV2640_SENSOR_COM8       0x13
#define OV2640_SENSOR_COM9       0x14
#define OV2640_SENSOR_COM10      0x15
#define OV2640_SENSOR_HREFST     0x17
#define OV2640_SENSOR_HREFEND    0x18
#define OV2640_SENSOR_VSTART     0x19
#define OV2640_SENSOR_VEND       0x1A
#define OV2640_SENSOR_MIDH       0x1C
#define OV2640_SENSOR_MIDL       0x1D
#define OV2640_SENSOR_AEW        0x24
#define OV2640_SENSOR_AEB        0x25
#define OV2640_SENSOR_W          0x26
#define OV2640_SENSOR_REG2A      0x2A
#define OV2640_SENSOR_FRARL      0x2B
#define OV2640_SENSOR_ADDVSL     0x2D
#define OV2640_SENSOR_ADDVHS     0x2E
#define OV2640_SENSOR_YAVG       0x2F
#define OV2640_SENSOR_REG32      0x32
#define OV2640_SENSOR_ARCOM2     0x34
#define OV2640_SENSOR_REG45      0x45
#define OV2640_SENSOR_FLL        0x46
#define OV2640_SENSOR_FLH        0x47
#define OV2640_SENSOR_COM19      0x48
#define OV2640_SENSOR_ZOOMS      0x49
#define OV2640_SENSOR_COM22      0x4B
#define OV2640_SENSOR_COM25      0x4E
#define OV2640_SENSOR_BD50       0x4F
#define OV2640_SENSOR_BD60       0x50
#define OV2640_SENSOR_REG5D      0x5D
#define OV2640_SENSOR_REG5E      0x5E
#define OV2640_SENSOR_REG5F      0x5F
#define OV2640_SENSOR_REG60      0x60
#define OV2640_SENSOR_HISTO_LOW  0x61
#define OV2640_SENSOR_HISTO_HIGH 0x62


/*=======================================================================================
                      各类字符化常数和硬件设计相关的输入／输出引脚定义
=======================================================================================*/
/*--------------------------------------------------------------------------------------
的输入／输出引脚定义：
--------------------------------------------------------------------------------------*/
#define cOv2640PclkPin    GPIO_PIN_4
#define cOv2640PclkPort   GPIOB

// 数据
#define cOv2640DataPin    0xff
#define cOv2640DataPort   GPIOC

// VSYNC
#define cOv2640VsyncPin    GPIO_PIN_11
#define cOv2640VsyncPort   GPIOB

// RST
#define cOv2640RstPin    GPIO_PIN_15
#define cOv2640RstPort   GPIOB

// HPEF
#define cOv2640HpefPin    GPIO_PIN_8
#define cOv2640HpefPort   GPIOC

// PWDN
#define cOv2640PwdnPin    GPIO_PIN_3
#define cOv2640PwdnPort   GPIOB


// power
#define cOv2640PowerPin    GPIO_PIN_0
#define cOv2640PowerPort   GPIOB



// 复位
#define OV_RST_H()   HAL_GPIO_WritePin(cOv2640RstPort, cOv2640RstPin, GPIO_PIN_SET)
#define OV_RST_L()   HAL_GPIO_WritePin(cOv2640RstPort, cOv2640RstPin, GPIO_PIN_RESET)

/*PWDN引脚，高电平关闭电源，低电平供电*/
#define OV_PWDN_H()  HAL_GPIO_WritePin(cOv2640PwdnPort, cOv2640PwdnPin, GPIO_PIN_SET)
#define OV_PWDN_L()  HAL_GPIO_WritePin(cOv2640PwdnPort, cOv2640PwdnPin, GPIO_PIN_RESET)

// 获取低8位
#define OV2640_DATA()   GPIOC->IDR & 0x00FF;


#define OV2640_VSYNC()  HAL_GPIO_ReadPin(cOv2640VsyncPort, cOv2640VsyncPin)
#define OV2640_HREF()   HAL_GPIO_ReadPin(cOv2640HpefPort, cOv2640HpefPin)
#define OV2640_PCLK()   HAL_GPIO_ReadPin(cOv2640PclkPort, cOv2640PclkPin)


// power  0:开，有电 1:关，无电
#define OV_POWER_H()   HAL_GPIO_WritePin(cOv2640PowerPort, cOv2640PowerPin, GPIO_PIN_SET)
#define OV_POWER_L()   HAL_GPIO_WritePin(cOv2640PowerPort, cOv2640PowerPin, GPIO_PIN_RESET)



/*======================================================================================
                             全局变量数据结构类型定义
======================================================================================*/
/*--------------------------------------------------------------------------------------
的全局数据结构类型定义 ：  
--------------------------------------------------------------------------------------*/
typedef struct 
{
  unsigned char Step;
  unsigned short StepDelay;
}OV2640Stru;


typedef struct 
{
  unsigned char InitOk:      1;    // 初始化
  unsigned char CatchJpg:    1;    // 0:未捕捉，1：捕捉到了
  unsigned char Finished:    1;    // 结束标记

  unsigned char StartFlg:    1;

  unsigned char CatchNow:    1;
}OV2640Bits;

/*=======================================================================================
                                         全局常量声明                                    
=======================================================================================*/
/*---------------------------------------------------------------------------------------
的全局常量声明：
---------------------------------------------------------------------------------------*/


/*=======================================================================================
                                         全局变量声明                                    
=======================================================================================*/
/*---------------------------------------------------------------------------------------
的全局变量声明：
---------------------------------------------------------------------------------------*/
extern OV2640Stru gstvOv2640;
extern OV2640Bits gbitOv2640;


/*=======================================================================================
                                 源程序文件中的函数原型声明
=======================================================================================*/



/*!
 * \fn     Ov2640Deal_Init
 * \brief  OV2640相关IO初始化
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
unsigned char Ov2640Deal_Init(void);

/*!
 * \fn     Ov2640PowerDownMode
 * \brief  掉电模式
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void Ov2640PowerDownMode(void);


/*!
 * \fn     Ov2640Deal_Manage
 * \brief  OV2640管理
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void Ov2640Deal_Manage(void);


/*!
 * \fn     Ov2640DealClearSram
 * \brief  清除内存
 *          
 * \param  [in] void   #
 * 
 * \retval void O
 */
 void Ov2640DealClearSram(void);

/*!
 * \fn     Ov2640StartRunTask
 * \brief  启动捕捉
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void Ov2640StartRunTask(void);


/*!
 * \fn     UART_SendByte
 * \brief  发送一个字节的函数
 *          
 * \param  [in] uint8_t byte   #
 * 
 * \retval void
 */
void UART_SendByte(uint8_t byte);


/*!
 * \fn     OV2640_Speed_Ctrl
 * \brief  OV2640速度控制
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void OV2640_Speed_Ctrl(void);

/*!
 * \fn     OV2640_Jpg_Photo
 * \brief  OV2640拍照jpg图片
 *          
 * 
 * \retval unsigned char
 */
unsigned char OV2640_Jpg_Photo(void);

/*!
 * \fn     OV2640_Test
 * \brief  OV2640拍照测试
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void OV2640_Test(void);


/*!
 * \fn     OV2640OpenPower
 * \brief  打开OV2640电源
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void OV2640OpenPower(void);



/*!
 * \fn     OV2640ClosePower
 * \brief  关闭OV2640电源
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void OV2640ClosePower(void);


/*!
 * \fn     OV2640_JPEG_Mode
 * \brief  OV2640切换为JPEG模式
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void OV2640_JPEG_Mode(void); 


/*!
 * \fn     OV2640_RGB565_Mode
 * \brief  OV2640切换为RGB565模式
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void OV2640_RGB565_Mode(void); 

/*!
 * \fn     OV2640_Auto_Exposure
 * \brief  OV2640自动曝光等级设置
 *         level:0~4
 * \param  [in] unsigned char level   #
 * 
 * \retval void
 */
void OV2640_Auto_Exposure(unsigned char level);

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
void OV2640_Light_Mode(unsigned char mode);

/*!
 * \fn     OV2640_Color_Saturation
 * \brief  色度设置
 *          
 * \param  [in] unsigned char sat   #
 * 
 * \retval void
 */
void OV2640_Color_Saturation(unsigned char sat);


/*!
 * \fn     OV2640_Brightness
 * \brief  亮度设置
 *          
 * \param  [in] unsigned char bright   #
 * 
 * \retval void
 */
void OV2640_Brightness(unsigned char bright);


/*!
 * \fn     OV2640_Contrast
 * \brief  对比度设置
 *          
 * \param  [in] unsigned char contrast   #
 * 
 * \retval void
 */
void OV2640_Contrast(unsigned char contrast);



/*!
 * \fn     OV2640_Special_Effects
 * \brief  特效设置
 *          
 * \param  [in] unsigned char eft   #
 * 
 * \retval void
 */
void OV2640_Special_Effects(unsigned char eft);


/*!
 * \fn     OV2640_Color_Bar
 * \brief  彩条测试
 *          
 * \param  [in] unsigned char sw   #
 * 
 * \retval void
 */
void OV2640_Color_Bar(unsigned char sw);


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
void OV2640_Window_Set(unsigned short sx,unsigned short sy,unsigned short width,unsigned short height);


/*!
 * \fn     OV2640_OutSize_Set
 * \brief  设置图像输出大小
 *          
 * \param  [in] unsigned short width    #
 * \param  [in] unsigned short height   #
 * 
 * \retval unsigned char
 */
unsigned char OV2640_OutSize_Set(unsigned short width,unsigned short height);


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
unsigned char OV2640_ImageWin_Set(unsigned short offx,unsigned short offy,unsigned short width,unsigned short height);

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
unsigned char OV2640_ImageSize_Set(unsigned short width,unsigned short height);






/*=======================================================================================
下面这三条指令是用于与上面三条区分编译系统为 C++ 或 C 的预处理指令相对应。用于指定
 extern "C" 链接指示符作用域，此处的"}"与上面的"{"相对应，为链接指示符作用结束符。
=======================================================================================*/
#ifdef __cplusplus
}
#endif

#endif
/*
*****************************************************************************************
                                 本Ｃ语言源程序文件到此结束
*****************************************************************************************
*/


