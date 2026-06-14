#include "usart.h"



/*
函数功能：USART1配置
函数作者：WRH
备注：
PA9----USART1_TX----复用推挽输出
PA10---USART1_RX----浮空输入
*/
void USART1_Config(uint32_t brr)
{
	//时钟使能
	RCC->APB2ENR |= (0X1<<2);//PA
	RCC->APB2ENR |= (0X1<<14);//USART1
	//GPIO配置
	GPIOA->CRH &= ~(0XFF<<4);
	GPIOA->CRH |= (0X4B<<4);
	//USART1配置
	USART1->CR1 &= ~(0X1<<12);//选择字长为8位
	USART1->CR1 &= ~(0X1<<10);//禁止校验
	USART1->CR1 |= (0X1<<5);//接收中断请求开放
	USART1->CR1 |= (0X1<<4);//空闲中断请求开放
	USART1->CR1 |= (0X1<<3);//发送器使能
	USART1->CR1 |= (0X1<<2);//接收器使能
	USART1->CR2 &= ~(0x3<<12);//选择一个停止位
	//波特率设置
	float DIV,DIV_F;
	int DIV_M;
	DIV = 72000000.0/16/brr;
	DIV_M = (int)DIV;
	DIV_F = DIV-DIV_M;
	USART1->BRR = DIV_M<<4 | (int)(DIV_F*16);
	//NVIC配置
	//中断优先级设置
	NVIC_SetPriority(USART1_IRQn,0);//抢占和次级优先级都为0
	//中断使能
	NVIC_EnableIRQ(USART1_IRQn);
	
	//USART1使能
	USART1->CR1 |= (0X1<<13);
}

/*
函数功能：USART1发送一个字符
函数作者：WRH

*/
void USART1_SendC(uint8_t data)
{
	//等待上次发送完成
	while(!(USART1->SR & (0X1<<6)));
	USART1->DR = data;
}

/*
函数功能：USART1发送字符串
函数作者：WRH

*/
void USART1_SendStr(uint8_t *data,uint8_t len)
{
	while(len--)
	{
		USART1_SendC(*data);
		data++;
		
	}
	
}

char CMD0[]="开灯";
char CMD1[]="关灯";


uint8_t USART1_Recv[255]={0};
uint8_t cnt=0;
int temp;
void USART1_IRQHandler(void)
{
	if(USART1->SR & (0X1<<5))//判断是否发生接收中断
	{
		USART1->SR &= ~(0X1<<5);//清除接收中断标志
		USART1_Recv[cnt++] = USART1->DR;
	}
	if(USART1->SR & (0X1<<4))//判断是否发生空闲中断
	{
		//清除空闲中断标志
		temp = USART1->SR;
		temp = USART1->DR;
		if(strcmp(CMD0,USART1_Recv)==0)
		{
			GPIOE->ODR &= ~(0x1<<5);//控制PE5引脚输出高电平，D1开灯
			
		}
		if(strcmp(CMD1,USART1_Recv)==0)
		{
			GPIOE->ODR |= (0x1<<5);//控制PE5引脚输出高电平，D1开灯
			
		}
		
		
		
		USART1_SendStr(USART1_Recv,cnt);//转发给电脑，显示收到的内容
		
		memset(USART1_Recv,0,cnt);
		cnt=0;
		
	}

}



int fputc(int c,FILE* file)
{
	
	
	USART1_SendC(c);
	return 0;
}



