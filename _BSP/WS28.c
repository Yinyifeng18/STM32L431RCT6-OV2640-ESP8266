/*
WS28 - Library for the WS281X series of RGB LED device IC.

Copyright 2018 Waiman

Supported devices:
WS2811 WS2812
*/

#include "WS28.h"
#include <math.h>

// 定义一条WS2812灯串
SW28_HandleTypeDef	hsw28;


// 用于显示缓存
static uint8_t buff_a[LED_ARR]= {BIT00};
// 用于发送缓存
static uint8_t buff_b[LED_ARR]= {BIT00};





/****************************************************************************
* 名    称： Sw28_Init(SW28_HandleTypeDef *swObj, uint8_t pixelLen)
* 功    能：
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void Sw28_Init(SW28_HandleTypeDef *swObj, uint8_t pixelLen)
{
    swObj->PixelLen = pixelLen;
    swObj->BuffLen = pixelLen*12+1;
    swObj->BuffPoint = buff_a;
    swObj->SendPoint = buff_b;
    swObj->Brightness = 255;
    *(swObj->BuffPoint +swObj->BuffLen-1)  = 0xFE;	//

    swObj->Status = READY;
    Sw28_AllBlock(swObj);
    Sw28_Show(swObj);
}




/****************************************************************************
* 名    称：void Sw28_AllBlock(void)
* 功    能：关闭颜色
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void Sw28_AllBlock(SW28_HandleTypeDef *swObj)
{
    memset(swObj->BuffPoint,BIT00,(swObj->BuffLen-1));
    swObj->Status = READY;
}



/****************************************************************************
* 名    称：Sw28_SetPixelsColor(SW28_HandleTypeDef *swObj, uint8_t pix, Color_UnionDef color)
* 功    能：设置指定LED的颜色
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void Sw28_SetPixelsColor(SW28_HandleTypeDef *swObj, uint8_t pix, Color_UnionDef color)
{
    uint8_t i;
    uint8_t tmp;
    uint8_t	*pb = swObj->BuffPoint + pix*12+11;
	color = Sw28_ScaleColor(swObj->Brightness, color);
    for(i=0; i<12; i++)
    {
        tmp = (uint8_t)(color.colorful&0x00000003);
        switch(tmp)
        {
        case 0x00:
            *pb = BIT00;
            break;
        case 0x01:
            *pb = BIT01;
            break;
        case 0x02:
            *pb = BIT10;
            break;
        case 0x03:
            *pb = BIT11;
            break;
        }
        color.colorful = color.colorful >>2;
        pb--;
    }
}


/****************************************************************************
* 名    称：Sw28_SetPixelsC(SW28_HandleTypeDef *swObj, uint8_t pix, Color_UnionDef color)
* 功    能：设置指定LED的颜色
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void Sw28_SetPixelsC(SW28_HandleTypeDef *swObj, uint8_t pix, Color_UnionDef color)
{
    uint8_t i;
    uint8_t tmp;
    uint8_t	*pb = swObj->BuffPoint + pix*12+11;
    for(i=0; i<12; i++)
    {
        tmp = (uint8_t)(color.colorful&0x00000003);
        switch(tmp)
        {
        case 0x00:
            *pb = BIT00;
            break;
        case 0x01:
            *pb = BIT01;
            break;
        case 0x02:
            *pb = BIT10;
            break;
        case 0x03:
            *pb = BIT11;
            break;
        }
        color.colorful = color.colorful >>2;
        pb--;
    }
}



/****************************************************************************
* 名    称：Sw28_SetAllColor(SW28_HandleTypeDef *swObj, Color_UnionDef color)
* 功    能：设置所以LED使用同一颜色
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void Sw28_SetAllColor(SW28_HandleTypeDef *swObj, Color_UnionDef color)
{
    uint8_t i;
    uint8_t *dest = swObj->BuffPoint+12;
    Sw28_SetPixelsColor(swObj,0,color);
    for(i=1; i<swObj->PixelLen; i++)
    {
        memcpy(dest, swObj->BuffPoint, (12*sizeof(uint8_t)));
        dest+=12;
    }
    swObj->Status = READY;
}




/****************************************************************************
* 名    称：uint32_t Sw28_GetPixelColor(SW28_HandleTypeDef *swObj, uint16_t pix)
* 功    能：
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
Color_UnionDef Sw28_GetPixelColor(SW28_HandleTypeDef *swObj, uint16_t pix)
{
    uint8_t i;
    uint32_t tmp;
    Color_UnionDef color= {0};
    uint8_t	*pb = swObj->BuffPoint + pix*12+11;
    for(i=0; i<12; i++)
    {
        switch(*pb)
        {
        case BIT00:
            tmp = 0x0;
            break;
        case BIT01:
            tmp = 0x1;
            break;
        case BIT10:
            tmp = 0x2;
            break;
        case BIT11:
            tmp = 0x3;
            break;
        }
        color.colorful |= (tmp<<(i<<1));
        pb--;
    }
    return color;
}



/****************************************************************************
* 名    称：Sw28_Show(void)
* 功    能：
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void Sw28_Show(SW28_HandleTypeDef *swObj)
{
    // SPI 空闲
    if (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_READY)
    {
        // 有缓存需要更新，更新显示缓存
        if(swObj->Status == READY) {
            memcpy(swObj->SendPoint, swObj->BuffPoint, swObj->BuffLen);
            swObj->Status = BUSY;
        }
        // 发送显示缓存
        if(HAL_SPI_Transmit_DMA(&hspi1, swObj->SendPoint, swObj->BuffLen) != HAL_OK)
        {
            Error_Handler();
        }
    }
}


/****************************************************************************
* 名    称：
* 功    能：
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
Color_UnionDef Sw28_ScaleColor(uint16_t scale, Color_UnionDef color)
{
    color.gezer.r = (color.gezer.r * scale) >> 8;
    color.gezer.g = (color.gezer.g * scale) >> 8;
    color.gezer.b = (color.gezer.b * scale) >> 8;
	color.gezer.w = (color.gezer.w * scale) >> 8;
    return color;
}


/****************************************************************************
* 名    称：Sw28_Show(void)
* 功    能：
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void Sw28_SetBrightness(SW28_HandleTypeDef *swObj, uint8_t b)
{
    uint8_t newBrightness = b + 1;
    uint8_t  oldBrightness = swObj->Brightness - 1; // De-wrap old brightness value
    Color_UnionDef c;
    uint16_t scale,i;

    if(newBrightness != swObj->Brightness) { // Compare against prior value
        // Brightness has changed -- re-scale existing data in RAM

        if(oldBrightness == 0) scale = 0; // Avoid /0
        else if(b == 255) scale = 65535 / oldBrightness;
        else scale = (((uint16_t)newBrightness << 8) - 1) / oldBrightness;

        for(i=0; i<swObj->PixelLen; i++)
        {
            c = Sw28_GetPixelColor(swObj,i);	//获取16bit颜色
            c = Sw28_ScaleColor(scale, c);
            Sw28_SetPixelsC(swObj,i,c);//设置颜色
        }
        swObj->Brightness = newBrightness;
    }
}





/****************************************************************************
* 名    称：
* 功    能：输入值0到255以获取颜色值。返回一个过渡颜色 r-g-b。
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
Color_UnionDef Wheel(uint8_t WheelPos)
{
    WheelPos = 255 - WheelPos;
    Color_UnionDef color= {0};
    if(WheelPos < 85)
    {
        color.gezer.r =(uint8_t)(255-WheelPos*3);
        color.gezer.g =0;
        color.gezer.b =(uint8_t)(WheelPos*3);
        return color;
    }
    if(WheelPos < 170) {
        WheelPos -= 85;
        color.gezer.r =0;
        color.gezer.g =(uint8_t)(WheelPos*3);
        color.gezer.b =(uint8_t)(255-WheelPos*3);
        return color;
    }
    WheelPos -= 170;
    color.gezer.r =(uint8_t)(WheelPos*3);
    color.gezer.g =(uint8_t)(255-WheelPos*3);
    color.gezer.b =0;
    return color;
}




/****************************************************************************
* 名    称：
* 功    能：输入值0到255以获取颜色值。返回一个过渡颜色 r-g-b。
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
void set_all_hsv(SW28_HandleTypeDef *swObj, uint16_t hue, uint8_t sat, uint8_t val)
{
    Sw28_SetAllColor(swObj,hsv2rgb(hue, sat, val));
}




/****************************************************************************
* 名    称：
* 功    能：使用色调调色
* 入口参数：hue：色调，saturation：饱和度，brightness：亮度
* 出口参数：
* 说    明：
****************************************************************************/
Color_UnionDef hsv2rgb(uint16_t hue, uint8_t sat, uint8_t val)
{
    /* BETA */

    /* finally thrown out all of the float stuff and replaced with uint16_t
    *
    * hue: 0-->360 (hue, color)
    * sat: 0-->255 (saturation)
    * val: 0-->255 (value, brightness)
    *
    */

    hue = hue % 360;
    Color_UnionDef color= {0};
	uint16_t cR,cB,cG;
    uint8_t sector = hue / 60;
    uint8_t rel_pos = hue - (sector * 60);
    //uint16_t const mmd = 65025;	// 255 * 255 /* maximum modulation depth */
    uint16_t top = val * 255;
    uint16_t bottom = val * (255 - sat);	/* (val*255) - (val*255)*(sat/255) */
    uint16_t slope = (uint16_t) (val) * (uint16_t) (sat) / 120;	/* dy/dx = (top-bottom)/(2*60) -- val*sat: modulation_depth dy */
    uint16_t a = bottom + slope * rel_pos;
    uint16_t b = bottom + (uint16_t) (val) * (uint16_t) (sat) / 2 + slope * rel_pos;
    uint16_t c = top - slope * rel_pos;
    uint16_t d = top - (uint16_t) (val) * (uint16_t) (sat) / 2 - slope * rel_pos;

    if (sector == 0) {
        cR = c;
        cG = a;
        cB = bottom;
    } else if (sector == 1) {
        cR = d;
        cG = b;
        cB = bottom;
    } else if (sector == 2) {
        cR = bottom;
        cG = c;
        cB = a;
    } else if (sector == 3) {
        cR = bottom;
        cG = d;
        cB = b;
    } else if (sector == 4) {
        cR = a;
        cG = bottom;
        cB = c;
    } else {
        cR = b;
        cG = bottom;
        cB = d;
    }

    color.gezer.r = (uint8_t) (cR / 255);
    color.gezer.g = (uint8_t) (cG / 255);
    color.gezer.b = (uint8_t) (cB / 255);
    return color;
}


/****************************************************************************
* 名    称：
* 功    能：uint32_t 转换成 Color_UnionDef
* 入口参数：
* 出口参数：
* 说    明：
****************************************************************************/
Color_UnionDef int2color(uint32_t var)
{
	Color_UnionDef color = {.colorful=var};
	return color;
}






/*&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&*/
//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
//					效果函数
//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
/*&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&*/



/****************************************************************************
* 名    称：
* 功    能：彩虹
* 入口参数：
* 出口参数：
* 说    明：Adafruit NeoPixel Lib
****************************************************************************/
void rainbow(SW28_HandleTypeDef *swObj, uint16_t wait)
{
    uint16_t i, j;
    for(j=0; j<256; j++)
    {
        for(i=0; i<swObj->PixelLen; i++)
        {
            Sw28_SetPixelsColor(swObj,i, Wheel((i+j) & 255));
        }
        swObj->Status = READY;
        Sw28_Show(swObj);
        HAL_Delay (wait);
    }
}



/****************************************************************************
* 名    称：
* 功    能：略有不同, 这使得彩虹均匀分布在整个
* 入口参数：
* 出口参数：
* 说    明：Adafruit NeoPixel Lib
****************************************************************************/
void rainbowCycle(SW28_HandleTypeDef *swObj, uint16_t wait)
{
    uint16_t i, j;
    for(j=0; j<256*5; j++)
    {   // 5 cycles of all colors on wheel
        for(i=0; i< swObj->PixelLen; i++)
        {
            Sw28_SetPixelsColor(swObj,i, Wheel(((i * 256 / swObj->PixelLen) + j) & 255));
        }
        swObj->Status = READY;
        Sw28_Show(swObj);
        HAL_Delay (wait);
    }
}


/****************************************************************************
* 名    称：
* 功    能：剧场式的爬行灯。
* 入口参数：
* 出口参数：
* 说    明：Adafruit NeoPixel Lib
****************************************************************************/
void theaterChase(SW28_HandleTypeDef *swObj, Color_UnionDef c, uint16_t wait)
{
    for (int j=0; j<10; j++)
    {   //do 10 cycles of chasing
        for (int q=0; q < 3; q++)
        {
            for (uint16_t i=0; i < swObj->PixelLen; i=i+3)
            {
                Sw28_SetPixelsColor(swObj,i+q, c);    //turn every third pixel on
            }
            swObj->Status = READY;
            Sw28_Show(swObj);
            HAL_Delay(wait);

            for (uint16_t i=0; i < swObj->PixelLen; i=i+3)
            {
                Sw28_SetPixelsColor(swObj,i+q, int2color(0));        //turn every third pixel off
            }
            swObj->Status = READY;
            Sw28_Show(swObj);
            HAL_Delay(2);
        }
    }
}


/****************************************************************************
* 名    称：
* 功    能：具有彩虹效果的剧场式爬行灯
* 入口参数：
* 出口参数：
* 说    明：Adafruit NeoPixel Lib
****************************************************************************/
void theaterChaseRainbow(SW28_HandleTypeDef *swObj, uint16_t wait)
{
    uint16_t j,q,i;
    for (j=0; j < 256; j++)
    {   // cycle all 256 colors in the wheel
        for (q=0; q < 3; q++)
        {
            for (i=0; i < swObj->PixelLen; i=i+3)
            {
                Sw28_SetPixelsColor(swObj,i+q, Wheel( (i+j) % 255));    //turn every third pixel on
            }
            swObj->Status = READY;
            Sw28_Show(swObj);
            HAL_Delay(wait);

            for (i=0; i < swObj->PixelLen; i=i+3)
            {
                Sw28_SetPixelsColor(swObj,i+q, int2color(0));        //turn every third pixel off
            }
            swObj->Status = READY;
            Sw28_Show(swObj);
            HAL_Delay(wait);
        }
    }
}

/****************************************************************************
* 名    称：
* 功    能：颜色填充一个后的点
* 入口参数：
* 出口参数：
* 说    明：Adafruit NeoPixel Lib
****************************************************************************/
void colorWipe(SW28_HandleTypeDef *swObj, Color_UnionDef c, uint16_t wait)
{
    uint16_t i=0;
    for( i=0; i<swObj->PixelLen; i++)
    {
        Sw28_SetPixelsColor(swObj,i, c);
        swObj->Status = READY;
        Sw28_Show(swObj);
        HAL_Delay(wait);
    }
}





/****************************************************************************
* 名    称：
* 功    能：指定颜色闪动
* 入口参数：
* 出口参数：
* 说    明：Adafruit NeoPixel Lib
****************************************************************************/
void blink_all(SW28_HandleTypeDef *swObj, Color_UnionDef color, uint8_t times, uint16_t wait)
{
    uint8_t i;
    for (i = 0; i < times; i++) 
	{
        Sw28_SetAllColor(swObj, color);
        swObj->Status = READY;
        Sw28_Show(swObj);
        HAL_Delay(wait);

        Sw28_AllBlock(swObj);	// off
        swObj->Status = READY;
        Sw28_Show(swObj);
        HAL_Delay(wait);
    }
}




// -----------------------Function fader-------------------------------//
void fader(SW28_HandleTypeDef *swObj,  Color_UnionDef c, uint16_t wait)
{   
    uint8_t ctr1=0;
    Color_UnionDef color = c;
	uint8_t bri = swObj->Brightness;

	for (ctr1 = 0; ctr1 < bri; ctr1+=1)
    {
        Sw28_SetAllColor(swObj,color);
		Sw28_SetBrightness(swObj,ctr1);
        Sw28_Show(swObj);
        HAL_Delay(wait);
    }
    for (ctr1 = bri; ctr1 != 0; ctr1-=1)
    {
        Sw28_SetAllColor(swObj,color);
		Sw28_SetBrightness(swObj,ctr1);
        Sw28_Show(swObj);
        HAL_Delay(wait);
    }
	swObj->Brightness = bri;
}


// -----------------------Function fader_hue-------------------------------//
void fader_hue (SW28_HandleTypeDef *swObj, uint16_t wait)
{   /* cycle the color of the whole matrix */
    uint16_t ctr1;
    for (ctr1 = 0; ctr1 < 360; ctr1 = ctr1 + 3)
    {
        Sw28_SetAllColor(swObj,hsv2rgb(ctr1, 255, 255));
        Sw28_Show(swObj);
        HAL_Delay(wait);
    }
}


// -----------------------Function color_wave-------------------------------//
void color_wave (SW28_HandleTypeDef *swObj, uint8_t width)
{
    uint8_t led;
    Color_UnionDef color;
    static uint16_t shift = 0;
    for(led = 0; led < swObj->PixelLen; led++)
	{
        color = hsv2rgb(((uint16_t)(led) * (uint16_t)(width) + shift), 255, 255);
        Sw28_SetPixelsColor(swObj,led,color);
    }
    swObj->Status = READY;
    Sw28_Show(swObj);
    shift++;
}



void ppix(SW28_HandleTypeDef *swObj, uint16_t pix)
{
    uint8_t i;
    uint8_t	*pb = swObj->BuffPoint + pix*12;
    for(i=0; i<12; i++) {
        printf("%x\t",*pb);
        pb++;
    }
    printf("\r\n");
}



/**
* @brief  Function called from DMA1 IRQ Handler when Tx transfer is completed
* @param  None
* @retval None
*/
void DMA1_TransmitComplete_Callback(void)
{

}



/**
* @brief  Function called from DMA1 IRQ Handler when Rx transfer is completed
* @param  None
* @retval None
*/
void DMA1_ReceiveComplete_Callback(void)
{

}




/**
* @brief  Function called in case of error detected in SPI IT Handler
* @param  None
* @retval None
*/
void SPI_TransferError_Callback(void)
{

}

