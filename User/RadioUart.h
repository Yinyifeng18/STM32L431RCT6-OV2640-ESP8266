/*!
 ***************************************************************************************
 *
 *  Copyright ? 2017-2018 yifneg. All Rights Reserved.
 *
 * \file      RadioUart.h
 * \author    yifeng
 * \version   1.0
 * \date      2024年5月15日
 * \brief     无线模块通信处理头文件
 *
 *--------------------------------------------------------------------------------------
 * \attention
 *
 *
 ***************************************************************************************
 */

/*****************************************************************************************
 change history: 
    1.date  : 2024年5月15日
      author: yifeng
      change: create file

*****************************************************************************************/


/*=======================================================================================
下面两条指令是本头文件条件编译的预处理指令，用于防止本头文件被其他文件重复引用。
=======================================================================================*/
#ifndef _RadioUart_H_
#define _RadioUart_H_



/*========================================================================================
                                 本源程序包括的头文件                                     
建议：包含本项目的文件使用 #include "文件名.扩展名"，                                   
      包含系统库的文件使用 #include <文件名.扩展名> 。                                    
========================================================================================*/
#include "main.h"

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
#define cRadioRxSize        0x40         // 扩展防区总线接收数据缓冲区大小
#define cRadioTxSize        0x40         // 扩展防区总线发送数据缓冲区大小

#define cSysMacSize         4

/*---------------------------------------------------------------------------------------
的字符化常数定义：
----------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------------  
终端通讯协议命令关键字的字符化常数定义 ：  
--------------------------------------------------------------------------------------*/  
#define   cRadioGWGenAskID            0x00    // 网关通用应答 
#define   cRadioGWStateID             0x02    // 网关状态
#define   cRadioGWDateTimeID          0x03    // 网关时间 
#define   cRadioGWAddDevID            0x04    // 添加配件
#define   cRadioGWDelDevID            0x05    // 删除配件 

#define   cRadioGWOpateID             0x10    // 网关操作
#define   cRadioGWSwitchOpateID       0x11    // 开关操作 
#define   cRadioGWSirenOpateID        0x12    // 网关对警号操作
#define   cRadioGWIOMOduleOpateID     0x13    // 网关对IO模块操作

#define   cRadioGWGateDevVerID        0x8B   // 网关无线模块软件版本

/*--------------------------------------------------------------------------------------  
终端通讯协议命令关键字的字符化常数定义 ：  
--------------------------------------------------------------------------------------*/  
#define   cRadioDevGenAskID           0x80    // 配件通用应答 
#define   cRadioDevStateID            0x81    // 配件状态
#define   cRadioDevAddAskID           0x82    // 添加配件应答
#define   cRadioDevTestID             0x83    // 无线距离测试
#define   cRadioDevHeartTimeID        0x84    // 定时心跳时间
#define   cRadioDevRSSIID             0x85    // 配件的RSSI值
#define   cRadioDevJammerID           0x86    // 无线干扰
#define   cRadioDevGateWayMacID       0x87    // 网关无线模块MAC地址
#define   cRadioDevSelfDelID          0x88    // 网关自我删除


#define   cRadioDevBattCapacityID     0x90    // 电池容量
#define   cRadioDevBattVoltID         0x91    // 电池电压值
#define   cRadioDevRemoteOpateID      0x92    // 遥控器/紧急按钮操作
#define   cRadioDevAlarmOpateID       0x93    // 配件操作/警情
#define   cRadioDevTemperSetID        0x94    // 温度设定值(上限+下限)
#define   cRadioDevTemperValID        0x95    // 当前温度值
#define   cRadioDevHumiditySetID      0x96    // 湿度设定值(上限+下限)
#define   cRadioDevHumidityValID      0x97    // 当前湿度值
#define   cRadioDevIlluminationSetID  0x98    // 光照度设定值(上限+下限)
#define   cRadioDevIlluminationValID  0x99    // 当前光照度值
#define   cRadioDevPM25ValID          0x9A    // PM2.5值
#define   cRadioDevCOCO2ValID         0x9B    // CO/CO2浓度

#define   cRadioDevSirenSetID         0xA0    // 警号设置
#define   cRadioDevSocketStateID      0xA1    // 插座/触摸开关状态报告
#define   cRadioDevSocketSetID        0xA2    // 插座/触摸开关设置
#define   cRadioDevEnergyTotalID      0xA3    // 电能计量总消耗量
#define   cRadioDevEnergyCurrID       0xA4    // 电能计量当前有功功率
#define   cRadioDevEnergyDailyID      0xA5    // 电能计量当天有功功率
#define   cRadioDevPIRPulseID         0xA6    // 红外探测器灵敏度设置

#define   cRadioDevKeypadUseID        0xA9    // 键盘用户密码设置
#define   cRadioDevKeypadSetID        0xAA    // 键盘设置
#define   cRadioDevKeypadRFIDID       0xAB    // 键盘RFID类型设置
#define   cRadioDevIOModuleSOSCntID   0xAC    // IO模块SOS按键触发次数

#define   cRadioDevCurDateID          0x8B    // 时间参数不同时的当前日期




/*--------------------------------------------------------------------------------------  
网关对警号操作的字符化常数定义 ：  
--------------------------------------------------------------------------------------*/  
#define   cRadioSirenStopSound        0x00  // 停止报警声音 
#define   cRadioSirenArmSound         0x01  // 产生布防声音
#define   cRadioSirenDisarmSound      0x02  // 产生撤防声音
#define   cRadioSirenAlarmSound       0x03  // 产生报警声音

#define   cRadioSirenNoLight          0x00  // 无警灯闪烁
#define   cRadioSirenHaveLight        0x10  // 警灯闪烁

/*--------------------------------------------------------------------------------------  
键盘对网关操作的字符化常数定义 ：  
--------------------------------------------------------------------------------------*/  
#define   cRadioModuleDisarmOpate     0x00  // 撤防
#define   cRadioModuleHomearmOpate    0x01  // 在家布防
#define   cRadioModuleArmOpate        0x02  // 离家布防
#define   cRadioModuleSOSOpate        0x03  // 紧急报警


/*--------------------------------------------------------------------------------------
无线数据缓冲区大小字符化定义：
--------------------------------------------------------------------------------------*/
#define cRadioRxSize        0x40         // 扩展防区总线接收数据缓冲区大小
#define cRadioTxSize        0x40         // 扩展防区总线发送数据缓冲区大小


/*--------------------------------------------------------------------------------------
的字符化常数定义
--------------------------------------------------------------------------------------*/
#define cKeypadOverByte       20  
#define cRadioBufNum          0x10               // 传输数据报文内容缓冲区大小 
#define cRadioDataSize        0x10



#define cRadioWaitDevAckTick     5             // 等待配件应答超时10秒
#define cRadioWaitDevAckMax      2             // 等待终端登录请求应答次数




/*=======================================================================================
                      各类字符化常数和硬件设计相关的输入／输出引脚定义
=======================================================================================*/
/*--------------------------------------------------------------------------------------
的输入／输出引脚定义：
--------------------------------------------------------------------------------------*/


/*======================================================================================
                             全局变量数据结构类型定义
======================================================================================*/
/*--------------------------------------------------------------------------------------  
网关通用应答的全局枚举类型定义 ：  
--------------------------------------------------------------------------------------*/  
typedef enum  
{  
  EnGaGWGenAskSucc           =  0x00             , // 成功/确认
  EnGaGWGenAskFail                               , // 失败
  EnGaGWGenAskError                                // 消息有误（网关无此参数）  
} RadioGWGenAskEnum; 

/*--------------------------------------------------------------------------------------  
添加配件的全局枚举类型定义 ：  
--------------------------------------------------------------------------------------*/  
typedef enum  
{  
  EnAdGWInAddDev           =  0x00             , // 添加配件
  EnAdGWExitAddDev                               // 退出添加配件  
} RadioGWAddDevEnum; 


/*--------------------------------------------------------------------------------------  
配件通用应答的全局枚举类型定义 ：  
--------------------------------------------------------------------------------------*/  
typedef enum  
{  
  EnDaDevGenAskSucc           =  0x00             , // 成功/确认
  EnDaDevGenAskFail                               , // 失败
  EnDaDevGenAskError                                // 消息有误（网关无此参数） 
} RadioDevGenAskEnum; 

/*--------------------------------------------------------------------------------------  
网关操作的全局枚举类型定义 ：  
--------------------------------------------------------------------------------------*/  
typedef enum  
{  
  EnOpGWOpateDisarm           =  0x00           , // 撤防
  EnOpGWOpateHomeArm                            , // 在家布防
  EnOpGWOpateArm                                , // 离家布防
  EnOpGWOpateMute                               , // 静音
  EnOpGWOpateSelfTest                           , // 启动远程自检
  EnOpGWOpateOpenAlarmSound                     , // 开启报警声
  EnOpGWOpateCloseAlarmSound                       // 开启报警声
} RadioGWOpateEnum; 

/*--------------------------------------------------------------------------------------  
网关开关操作的全局枚举类型定义 ：  
--------------------------------------------------------------------------------------*/  
typedef enum  
{  
  EnSwGWSwitchClose           =  0x00            , // 关
  EnSwGWSwitchOpen                               , // 开
  EnOpGWSwitchFlipping                             // 翻转
} RadioGWSwitchEnum; 

/*--------------------------------------------------------------------------------------  
网关开关操作的全局枚举类型定义 ：  
--------------------------------------------------------------------------------------*/  
typedef enum  
{  
  EnReDevRemoteDisarm           =  0x00           , // 撤防
  EnReDevRemoteHomeArm                            , // 在家布防
  EnReDevRemoteArm                                , // 离家布防
  EnReDevRemoteSOS                                  // SOS
} RadioDevRemoteEnum; 

/*--------------------------------------------------------------------------------------  
配件报警的全局枚举类型定义 ：  
--------------------------------------------------------------------------------------*/  
typedef enum  
{  
  EnDaDevOpenDoor           =  0x00              , // 开门
  EnDaDevCloseDoor                               , // 关门
  EnDaDevTriggerTransient                        , // 触发（瞬态）
  EnDaDevTriggerContinued                        , // 触发（持续）
  EnDaDevTriggerContinuedRst                     , // 触发恢复（持续）
  EnDaDevTamperAlarm                             , // 防拆报警
  EnDaDevAcLoss                                  , // 交流电故障
  EnDaDevAcLossRst                               , // 交流电恢复
  EnDaDevBattLow                                 , // 电池低电
  EnDaDevBattLowRst                              , // 电池低电恢复
  EnDaDevFault                                   , // 配件故障
  EnDaDevFaultRst                                , // 配件故障恢复
  EnDaDevSOSAlarm                                , // 紧急报警
  EnDaDevSimulationAlarm                         , // 模拟报警
  EnDaDevConnectionNormal                        , // 连接正常
  EnDaDevLeaking                                 , // 漏水
  EnDaDevLeakingRst                              , // 漏水恢复
  EnDaDevGasLeak                                 , // 燃气泄露
  EnDaDevGasLeakRst                              , // 燃气泄露恢复
  EnDaDevSmokeLeak                               , // 烟雾泄露
  EnDaDevSmokeLeakRst                            , // 烟雾泄露恢复
  EnDaDevTamperAlarmRst                            // 防拆报警恢复
} RadioDevAlarmEnum;

/*--------------------------------------------------------------------------------------  
消息类型的全局枚举类型定义 ：  
--------------------------------------------------------------------------------------*/  
typedef enum  
{  
  EnRmGWGenAsk           =  0x00              ,  // 网关通用应答
  EnRmGWWiteToDev                             , // 网关写参数到配件/网关无线模块
  EnRmGWReadFromDev                           , // 网关从配件读参数  
  EnRmGWDevReadFromGWAsk                      , // 配件从网关读数据应答  
  EnRmGWHeartbeatAsk                          , // 配件心跳应答  

  EnRmDevGenAsk           =  0x80              ,  // 配件/网关无线模块通用应答
  EnRmDevWiteToGW                              , // 配件写参数到网关
  EnRmDevGwReadFromDevAsk                      , // 网关从配件读参数应答  
  EnRmDevReadFromGW                            , // 配件从网关读数据  
  EnRmDevHeartbeat                               // 配件心跳  
 
} RadioMessEnum; 

/*--------------------------------------------------------------------------------------  
设备类型的全局枚举类型定义 ：  
--------------------------------------------------------------------------------------*/  
typedef enum  
{  
  EnDtGateway           =  0x00                , // 智能网关
  EnDtRemoteControl                            , // 智能遥控器
  EnDtEmergencyButton                          , // 智能紧急按钮  
  EnDtDoorSensor                               , // 智能门磁探测器  
  EnDtMotionSensor                             , // 智能被动红外探测器  
  EnDtSmokeAlarm                               , // 智能烟雾报警器
  EnDtGasAlarm                                 , // 智能可燃气体报警器  
  EnDtMonoxideAlarm                            , // 智能一能氧化碳报警器  
  EnDtWaterSensor                              , // 智能漏水探测器  
  EnDtMultiswitch                              , // 智能多功能开关  
  EnDtKeyboard                                 , // 智能键盘
  EnDtIndoorSiren                              , // 智能室内声光警号
  EnDtOutdoorSiren                             , // 智能户外声光警号  
  EnDtTemperatureSensor                        , // 智能温湿度探测器  
  EnDtVibrationSensor                          , // 智能震动探测器  
  EnDtDoorLock                                 , // 智能门锁
  EnDtCurtain                                  , // 智能窗帘  
  EnDtTouchSwitch1                             , // 智能触摸开关（1键）  
  EnDtTouchSwitch2                             , // 智能触摸开关（2键） 
  EnDtTouchSwitch3                             , // 智能触摸开关（3键） 
  EnDtSocket                                   , // 智能插座（1口）
  EnDtSocket2                                  , // 智能插座（2口）
  EnDtSocket3                                  , // 智能插座（3口）
  EnDtSocket4                                  , // 智能插座（4口）
  EnDtLEDDimmer                                , // 智能调光器
  EnDtWirelessSwitch                           , // 智能无线开关
  EnDtWirelessSwitchReceiver                   , // 智能无线开关接收器
  EnDtPetPIRSensor                             , // 智能防宠物被动红外探测器
  EnDtMotionWithCamera                         , // 智能被动红外带摄像机探测器 
  EnDtIOModule                                 , // 智能输入输出模块
  EnDtCurtainMotionSensor                      , // 智能幕帘红外探测器
  EnDtSwitchModule                             , // 智能开关模块
  EnDtForwardModule                            , // 智能转发模块
} DevTypeEnum;  



/*--------------------------------------------------------------------------------------
的全局数据结构类型定义 ：  
--------------------------------------------------------------------------------------*/
typedef struct 
{
  unsigned char WaitGWAck:      1;        // 等待配件/网关无线模块应答
  unsigned char WaitGetMakAck:  1;        // 等待终端登录请求应答
  unsigned char RxByteOver:     1;        // 接收到一个字节  
}RadioUartBits;



typedef struct 
{
 unsigned char  Mac[cSysMacSize]; 
}MacAddrStru;

/*--------------------------------------------------------------------------------------
系统故障标志数据结构类型定义:
--------------------------------------------------------------------------------------*/
typedef struct  
{  
 unsigned char    Alarm1:                 1; // 报警1 
 unsigned char    Alarm2:                 1; // 报警1 
 unsigned char    Alarm3:                 1; // 报警1 
 unsigned char    Alarm4:                 1; // 报警1 
 
 unsigned char    Resv1:                  1;  
 unsigned char    Resv2:                  1;  
 unsigned char    Resv3:                  1; 
 unsigned char    Resv4:                  1; 

 unsigned char    Resv5:                  1;  
 unsigned char    Resv6:                  1;  
 unsigned char    Resv7:                  1; 
 unsigned char    Resv8:                  1; 
 unsigned char    Resv9:                  1;  
 unsigned char    Resv10:                 1;  
 unsigned char    Resv11:                 1; 
 unsigned char    Resv12:                 1; 
}DevAlarmBits;  


/*--------------------------------------------------------------------------------------
系统故障标志数据结构类型定义:
--------------------------------------------------------------------------------------*/
typedef struct  
{  
  unsigned char    AC:                     1; // 交流电 
  unsigned char    Batt:                   1; // 电池 
  unsigned char    Tamper:                 1; // 防拆 
  unsigned char    Fault:                  1; // 故障 
  
  unsigned char    Online:                 1; // 在线离线
  unsigned char    UserAC:                 1; // 使用交流电
  unsigned char    UserBatt:               1; // 使用电池
  unsigned char    Electricity:            1; // 电量计算
 
  unsigned char    Resv5:                  1;  
  unsigned char    Resv6:                  1;  
  unsigned char    Resv7:                  1; 
  unsigned char    Resv8:                  1; 
  unsigned char    Resv9:                  1;  
  unsigned char    Resv10:                 1;  
  unsigned char    Resv11:                 1; 
  unsigned char    Resv12:                 1; 
}DevStateBits;  



typedef struct 
{
  unsigned char  TxSize                     ;  // 每次发送数据个数大小
  unsigned char  TxCnt                      ;  // 每次发送数据个数计数器
  unsigned char  TxBuf[cRadioTxSize]        ;  // 每次发送数据缓冲区
  unsigned char  RxSize                     ;  // 每次接收数据个数大小
  unsigned char  RxCnt                      ;  // 每次接收数据个数计数器
  unsigned char  RxBuf[cRadioRxSize]        ;  // 每次接收数据缓冲区

  unsigned short RxByteOver                 ;
  unsigned short RxTxTick                   ;  // 接收和发送时间

  DevAlarmBits   DevAlarm                   ; // 配件报警标志
  DevStateBits   DevState                    ;  // 配件状态  

  MacAddrStru    DevMac                     ;  // 网关MAC地址

  unsigned char  RssiVal;
}RadioUartStru;




/*--------------------------------------------------------------------------------------  
 键盘数据报文内容关键字指针函数的全局数据结构类型定义 ：  
--------------------------------------------------------------------------------------*/  
typedef struct  
{  
  unsigned char  Key;  
  void           (*RadioSubProgram)(void);  
} RadioMessKeyStru;  

/*--------------------------------------------------------------------------------------  
无线数据报文内容编码格式的全局数据结构类型定义 ：  
--------------------------------------------------------------------------------------*/  
typedef struct  
{  
  MacAddrStru    MacAddr                     ;  // 地址
  DevTypeEnum    DevType                     ;  // 配件类型 
  RadioMessEnum  MessType                    ;  // 消息类型
  unsigned char  Len                         ;  // 数据长度 （字节数）  
  unsigned char  Data[cRadioDataSize]        ;  // 数据报文内容  
} RadioDataStru;  


/*--------------------------------------------------------------------------------------  
 无线数据报文缓冲区队列的全局数据结构类型定义 ：  
 注：队头指针是用于处理操作索引 ，队尾指针是用于添加内容索引。  
--------------------------------------------------------------------------------------*/  
typedef struct  
{  
  unsigned char   Front                     ;  // 数据报文缓冲区队列的队头指针 （处理操作）  
  unsigned char   Rear                      ;  // 数据报文缓冲区队列的队尾指针 （添加内容）  
  unsigned char   Size                      ;  // 数据报文缓冲区队列的个数大小  
  unsigned char   Bytes                     ;  // 每个数据报文内容占用的字节长度  
  RadioDataStru   Buf[cRadioBufNum]        ;  // 数据报文内容 （Size×Bytes）  
} RadioDataQueue;  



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
/*--------------------------------------------------------------------------------------
无线接收任务标志的全局变量声明：
--------------------------------------------------------------------------------------*/
extern RadioUartBits gbitRadio;

/*--------------------------------------------------------------------------------------
无线接收的全局变量声明：
--------------------------------------------------------------------------------------*/
extern RadioUartStru gstvRadio;

/*--------------------------------------------------------------------------------------
串口全局变量声明：
--------------------------------------------------------------------------------------*/
extern UART_HandleTypeDef huart1;

/*--------------------------------------------------------------------------------------  
 无线数据报文缓冲区队列的全局变量声明 ：  
 注：队头指针是用于处理操作索引 ，队尾指针是用于添加内容索引。  
    继电器模块缓存区存在最后面的位置  
--------------------------------------------------------------------------------------*/  
extern RadioDataQueue  gstvRadioQue;  


/*=======================================================================================
                                 源程序文件中的函数原型声明
=======================================================================================*/



/*!
 * \fn     RadioUart_Init
 * \brief  无线通信初始化
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void RadioUart_Init(void);


/*!
 * \fn     HAL_UART_MspInit
 * \brief  串口IO口初始化
 *          
 * \param  [in] UART_HandleTypeDef* uartHandle   #
 * 
 * \retval void
 */
void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle);


/*!
 * \fn     HAL_UART_MspDeInit
 * \brief  默认配置
 *          
 * \param  [in] UART_HandleTypeDef* uartHandle   #
 * 
 * \retval void
 */
void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle);



/*!
 * \fn     RadioUartClearSram
 * \brief  初始化内存
 *          
 * \param  [in] void   #
 * 
 * \retval voids
 */
void RadioUartClearSram(void);

/*!
 * \fn     RadioUartManage
 * \brief  无线通信处理
 *          
 * \param  [in] void   #
 * 
 * \retval void
 */
void RadioUartManage(void);

/*!
 * \fn     RadioDevAlarmToGw
 * \brief  配件报警数据到网关
 *          
 * \param  [in] MacAddrStru   *MacAddr        #
 * \param  [in] DevTypeEnum   DevType         #
 * \param  [in] RadioDevAlarmEnum  DevAlarm   #
 * 
 * \retval void
 */
void RadioDevAlarmToGw(MacAddrStru   *MacAddr,    // 地址
                        DevTypeEnum   DevType,    // 配件类型
                        RadioDevAlarmEnum  DevAlarm    // 配件警情        
                      );
                      




/*------------------------------------------------------------------------------------  
 数据〖配件写参数到网关〗  
-------------------------------------------------------------------------------------*/  
void RadioTxDevWiteToGW(MacAddrStru   *MacAddr,    // 地址
                         DevTypeEnum   DevType,    // 配件类型
                         unsigned char Paralen,    // 参数总长度（包括参数总数）
                         unsigned char ParaSum,    // 参数总数
                         void         *pParaVal    // 参数值         
                     );

/*!
 * \fn     RadioDealClearRxBuf
 * \brief  清除接受缓存数据
 *          
 * \param  [in] UART_HandleTypeDef *huart   #
 * 
 * \retval void
 */
void RadioDealClearRxBuf(void);


/*!
 * \fn     HAL_UART_RxCpltCallback
 * \brief  UART1 接收回调函数
 *          
 * \param  [in] UART_HandleTypeDef *huart   #
 * 
 * \retval void
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);  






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


