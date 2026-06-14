#ifndef _SOFT_SPI_H_
#define _SOFT_SPI_H_

#include "stm32f10x.h"
#include "delay.h"

/*
接线说明
	管脚	模块
	VCC		VCC
	GND		GND
	SCLK	D0
	MOSI	D1 
	RES		RES
	DC		DC	
	CS		CS 				
*/

//SPISCLK
#define SPISCLK_ClockCmd RCC_APB2PeriphClockCmd
#define SPISCLK_Periph RCC_APB2Periph_GPIOB
#define SPISCLK_PORT GPIOB
#define SPISCLK_PIN GPIO_Pin_13
//SPIMOSI
#define SPIMOSI_ClockCmd RCC_APB2PeriphClockCmd
#define SPIMOSI_Periph RCC_APB2Periph_GPIOB
#define SPIMOSI_PORT GPIOB
#define SPIMOSI_PIN GPIO_Pin_15
//SPIRES
#define SPIRES_ClockCmd RCC_APB2PeriphClockCmd
#define SPIRES_Periph RCC_APB2Periph_GPIOB
#define SPIRES_PORT GPIOB
#define SPIRES_PIN GPIO_Pin_14

#define SPIDC_ClockCmd RCC_APB2PeriphClockCmd
#define SPIDC_Periph RCC_APB2Periph_GPIOB
#define SPIDC_PORT GPIOB
#define SPIDC_PIN GPIO_Pin_12




#define SOFT_SCLK(x)	(x)?(SPISCLK_PORT->ODR |= SPISCLK_PIN):(SPISCLK_PORT->ODR &= ~SPISCLK_PIN)
#define SOFT_MOSI(x)	(x)?(SPIMOSI_PORT->ODR |= SPIMOSI_PIN):(SPIMOSI_PORT->ODR &= ~SPIMOSI_PIN)	
#define SOFT_RES(x)		(x)?(SPIRES_PORT->ODR |= SPIRES_PIN):(SPIRES_PORT->ODR &= ~SPIRES_PIN)
#define SOFT_DC(x)		(x)?(SPIDC_PORT->ODR |= SPIDC_PIN):(SPIDC_PORT->ODR &= ~SPIDC_PIN)


void OLED_SoftSPIConfig(void);
uint8_t SOFTSP0_ReadAndWrite(uint8_t data);

#endif
