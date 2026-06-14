#include "gpio.h"


/*
函数功能：LED灯配置
函数作者：WRH
备注：
PB5----D0
PE5----D1
*/
void LED_Config(void)
{
	//PB时钟使能
	RCC->APB2ENR |= (0X1<<3);
	//PE时钟使能
	RCC->APB2ENR |= (0X1<<6);
	
	//D0配置
	GPIOB->CRL &= ~(0xf<<20);//清0，且不会影响其他未配置的位
	GPIOB->CRL |= (0x2<<20);//设置PB5引脚为通用推挽输出
	
	//D1配置
	GPIOE->CRL &= ~(0xf<<20);//清0，且不会影响其他未配置的位
	GPIOE->CRL |= (0x2<<20);//设置PA0引脚为上/下拉输入

}

/*
函数功能：按键配置
函数作者：WRH
备注：
PE4----KEY0
PA0----WKUP
*/
void KEY_Config(void)
{
	//PA时钟使能
	RCC->APB2ENR |= (0X1<<2);
	//PE时钟使能
	RCC->APB2ENR |= (0X1<<6);
	
	//WKUP配置
	GPIOA->CRL &= ~(0xf<<0);//清0，且不会影响其他未配置的位
	GPIOA->CRL |= (0x8<<0);//设置PA0引脚为上/下拉输入
	GPIOA->ODR &= ~(0x1<<0);//设置PA0引脚为下拉输入
	//KEY0配置
	GPIOE->CRL &= ~(0xf<<16);//清0，且不会影响其他未配置的位
	GPIOE->CRL |= (0x8<<16);//设置PA0引脚为上/下拉输入
	GPIOE->ODR |= (0x1<<4);//设置PA0引脚为上拉输入
	
}



/*
函数功能：BEEP配置
函数作者：WRH
备注：
PF0----BEEP

*/
void BEEP_Config(void)
{
	//PF时钟使能
	RCC->APB2ENR |= (0X1<<7);

	//PF0配置
	GPIOF->CRL &= ~(0xf<<0);//清0，且不会影响其他未配置的位
	GPIOF->CRL |= (0x3<<0);//设置PF0为通用推挽输出
}

/*
函数功能：BEEP配置
函数作者：WRH
备注：
PF0----BEEP

*/
void BEEP_On(uint32_t num)
{
	while(num--)
	{
		GPIOF->ODR |= (0X1<<0);//输出高电平
		DELAY_Nus(250);
		GPIOF->ODR &= ~(0X1<<0);//输出低电平
		DELAY_Nus(250);
	}
}







