#ifndef __DELAY_H_
#define __DELAY_H_


#include "stm32f10x.h"

#define	DELAY_Nms(X)	DELAY_Nus(1000*X)
void DELAY_Nus(uint32_t time);

#endif

