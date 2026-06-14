#ifndef _DHT11_H__
#define _DHT11_H__

#include "stm32f10x.h"
#include "delay.h"
#include "stdio.h"

#define				DATA_In					{GPIOD->CRH &= ~(0XF<<4);GPIOD->CRH |= (0X4<<4);}
#define				DATA_Out				{GPIOD->CRH &= ~(0XF<<4);GPIOD->CRH |= (0X3<<4);}
#define				DATA(X)					(X)?(GPIOD->ODR |= (0X1<<9)):(GPIOD->ODR &= ~(0X1<<9))


extern uint8_t data[5];


void DHT11_Config(void);
uint8_t DHT11_Getdata(void);

#endif

