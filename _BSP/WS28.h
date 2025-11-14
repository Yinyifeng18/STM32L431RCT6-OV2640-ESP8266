/*
WS28 - Library for the WS281X series of RGB LED device IC.

Copyright 2018 Waiman

Supported devices:
WS2811 WS2812
*/

#ifndef __WS28_H__
#define __WS28_H__


#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#ifndef _BSP_CONFIG_
//__________________________ F
#if defined (STM32F303xC)
#include "stm32f3xx_hal.h"
#endif
#if defined (STM32F103xB)
#include "stm32f1xx_hal.h"
#endif
	 
//__________________________ F0	 
#if defined (STM32F072xB) || defined (STM32F030x8)
#include "stm32f0xx_hal.h"
#endif
	 
//__________________________ L
#if defined (STM32L433xx)
#include "stm32l4xx_hal.h"
#endif
#if defined (STM32L151xB) || defined (STM32L151xBA)
#include "stm32l1xx_hal.h"
#endif
#if defined (STM32L053xx)
#include "stm32l0xx_hal.h"
#endif
//////////////////////////////////////////////////////////
#include <string.h>
#include "dma.h"
#include "spi.h" 
	 
#else	//////////////////////////////////////////////////
#include "BSP_pcb_config.h"
#endif




#define GRB	// WS2812
//#define RGB	// WS2811

#define PIXELS_LEN		(25)		// 一串的芯片数量
#define BUFF_LEN		(PIXELS_LEN*12)
#define LED_ARR			(BUFF_LEN+1)


#define MAX_BRIGHTNESS 	255	


#define BIT00			(0x88)
#define BIT01			(0x8E)
#define BIT10			(0xE8)
#define BIT11			(0xEE)


typedef enum
{
    BUSY = 0x00U,
    READY= 0x01U
} BSP_UpdateEnumDef;


typedef enum  
{
	CW,
	CCW
}DIRECTION_HandleTypeDef;


typedef struct
{
#ifdef GRB
	uint8_t g;
	uint8_t r;
	uint8_t b;
#else
	uint8_t w;
	uint8_t r;
	uint8_t g;
#endif
	uint8_t w;	// MSB
}Gezer_HandleTypeDef;


typedef union
{
	uint32_t 				colorful;
	Gezer_HandleTypeDef 	gezer;
}Color_UnionDef;




#ifdef GRB
#define BLACK			((Color_UnionDef)(0x00000000U))
#define RED				((uint32_t)(0x0000FF00U))
#define GREEN			((uint32_t)(0x000000FFU))
#define BLUE			((uint32_t)(0x00FF0000U))
#define YELLOW			((uint32_t)(0x0000FFFFU))
#define TURQUOISE		((uint32_t)(0x00FF00FFU))
#define PURPLE			((uint32_t)(0x00FFFF00U))
#define WHITE			((uint32_t)(0x00FFFFFFU))
#define Sw28_Color(r,g,b) 	(((uint32_t)b << 16) | ((uint32_t)r <<  8) | g)


#else
#define BLACK			((uint32_t)(0x00000000U))
#define RED				((uint32_t)(0x0000FF00U))
#define GREEN			((uint32_t)(0x00FF0000U))
#define BLUE			((uint32_t)(0x000000FFU))
#define YELLOW			((uint32_t)(0x00FFFF00U))
#define TURQUOISE		((uint32_t)(0x00FF00FFU))
#define PURPLE			((uint32_t)(0x0000FFffU))
#define WHITE			((uint32_t)(0x00FFFFFFU))
#define color32(r,g,b) (((uint32_t)b << 16) | ((uint32_t)g <<  8) | r)
#endif


typedef struct
{
    uint8_t *   		BuffPoint;			/*!< 缓存指针        */
    uint8_t *   		SendPoint;			/*!< 发送指针        */
    uint8_t 			Brightness;			/*!< 亮度参数        */
    uint16_t           	PixelLen;			/*!< 像素数量        */
    uint16_t           	BuffLen;			/*!< 缓存长度        */
    __IO BSP_UpdateEnumDef    Status;		/*!< 状态            */
} SW28_HandleTypeDef;



extern SW28_HandleTypeDef	hsw28;

//**************************************************************************************
extern 	void Sw28_Init(SW28_HandleTypeDef *swObj,uint8_t Len);
extern 	void Sw28_Show(SW28_HandleTypeDef *swObj);

extern 	void Sw28_SetPixelsColor(SW28_HandleTypeDef *swObj,uint8_t pix,Color_UnionDef color);
extern 	void Sw28_SetAllColor(SW28_HandleTypeDef *swObj,Color_UnionDef color);
extern 	void Sw28_AllBlock(SW28_HandleTypeDef *swObj);

extern 	void Sw28_SetBrightness(SW28_HandleTypeDef *swObj, uint8_t b);
extern 	void Sw28_Color2RGB(Color_UnionDef color, uint8_t* r, uint8_t* g, uint8_t* b);
//extern 	uint32_t Sw28_Color(uint8_t r, uint8_t g, uint8_t b);

extern 	Color_UnionDef Sw28_GetPixelColor(SW28_HandleTypeDef *swObj, uint16_t pix);
extern 	Color_UnionDef Sw28_ScaleColor(uint16_t scale, Color_UnionDef color);
extern 	Color_UnionDef Wheel(uint8_t WheelPos);
extern 	Color_UnionDef hsv2rgb(uint16_t hue, uint8_t sat, uint8_t val);
extern 	Color_UnionDef int2color(uint32_t var);
/*&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&*/
//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
//					效果函数
//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
/*&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&*/

extern 	void rainbow(SW28_HandleTypeDef *swObj, uint16_t wait);
extern 	void rainbowCycle(SW28_HandleTypeDef *swObj, uint16_t wait);
extern 	void theaterChase(SW28_HandleTypeDef *swObj, Color_UnionDef c, uint16_t wait);
extern 	void theaterChaseRainbow(SW28_HandleTypeDef *swObj, uint16_t wait);
extern 	void colorWipe(SW28_HandleTypeDef *swObj, Color_UnionDef c, uint16_t wait);

extern 	void blink_all(SW28_HandleTypeDef *swObj, Color_UnionDef color, uint8_t times, uint16_t wait);

extern 	void fader(SW28_HandleTypeDef *swObj,  Color_UnionDef c, uint16_t wait);
extern 	void fader_hue (SW28_HandleTypeDef *swObj, uint16_t wait);
extern 	void color_wave (SW28_HandleTypeDef *swObj, uint8_t width);

extern  void ppix(SW28_HandleTypeDef *swObj, uint16_t pix);
#endif
