#ifndef __IIC_H_
#define __IIC_H_


#include "stm32f10x.h"
#include "delay.h"
#include "stdio.h"

#define SDA_OUT(X)	(X)?(GPIOG->ODR |= (0X1<<9)):(GPIOG->ODR &= ~(0X1<<9))
#define SCL_OUT(X)	(X)?(GPIOB->ODR |= (0X1<<15)):(GPIOB->ODR &= ~(0X1<<15))
#define	SDA_SEND	{GPIOG->CRH &= ~(0XF<<4);GPIOG->CRH |= (0X3<<4);}
#define	SDA_RECV	{GPIOG->CRH &= ~(0XF<<4);GPIOG->CRH |= (0X4<<4);}
#define SDA_IN		(GPIOG->IDR & (0X1<<9))
#define CRC_MODEL 0x131


void IIC_Config(void);
void IIC_Start(void);
void IIC_STOP(void);
void IIC_Send(uint8_t data);
uint8_t IIC_Recv(void);
uint8_t SHT20_ACK(void);
void Master_ACK(uint8_t ACK);

void OLED_Write(uint8_t data,uint8_t mode);


#endif

