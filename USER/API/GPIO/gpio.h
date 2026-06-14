#ifndef __GPIO_H_
#define __GPIO_H_


#include "stm32f10x.h"
#include "delay.h"



void LED_Config(void);
void KEY_Config(void);
void BEEP_Config(void);
void BEEP_On(uint32_t num);

#endif

