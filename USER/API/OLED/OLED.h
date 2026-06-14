#ifndef _OLED_H_
#define _OLED_H_

#include "stm32f10x.h"
#include "soft_spi.h"
#include "delay.h"
#include "font.h"
#include "iic.h"
//定义屏幕大小
#define OLED_WIGH 128
#define OLED_PAGE 8

#define OLED_CLOSE 	0X00
#define OLED_OPEN		0XFF	

//#define OLED_CS(x)	SOFT_CS(x)	
#define OLED_RES(x)	SOFT_RES(x)
#define OLED_DC(x)	SOFT_DC(x)

typedef enum
{
	OLED_CMD=0,
	OLED_DATA
}OLED_MODE;

uint8_t OLED_ReadWriteByte(uint8_t Data,OLED_MODE Cmd);
void OLED_Config(void);
void OLED_SetPos(uint16_t x, uint16_t y);
void OLED_Clear(uint8_t data);
void OLED_ShowASCII(uint8_t page,uint8_t line,uint8_t *buf);
void OLED_ShowChinese(uint8_t page,uint8_t line,uint8_t *buf);
void OLED_ShowPhoto(uint8_t page,uint8_t line,uint8_t High,uint8_t Wide,uint8_t *buf);
void OLED_ShowString(uint8_t page,uint8_t line,uint8_t *str);//16*16，32*32/8*8

#endif
