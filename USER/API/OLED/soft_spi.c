#include "soft_spi.h"

/****************************
函数名称：OLED_SoftSPIConfig
函数作用：模拟SPI初始化
函数入口：无
函数出口：无
函数作者：WRH
创建时间：2021.04.21
修改时间：2021.04.22
补充说明：
	模拟SPI--SP0
		CPOL=0、CPHA=0
		CS：低电平选中--拉高
	管脚		功能							模式
	PB13		SCK     			  	通用推挽输出模式50MHz				
	PB15		MOSI  						通用推挽输出模式50MHz				
	PB14		RES								通用推挽输出模式50MHz				
	PB12		DC								通用推挽输出模式50MHz				
****************************/
void OLED_SoftSPIConfig(void)
{
	//时钟使能
	RCC->APB2ENR |= (0X1<<3);//GPIOB
	
	GPIOB->CRH &= ~(0XFFFF<<16);
	GPIOB->CRH |= (0X2232<<16);
	SOFT_SCLK(0);
	SOFT_RES(1);
}

/****************************
函数名称：SOFTSP0_ReadAndWrite
函数作用：模拟SP0收发数据
函数参数：s_data	用户需要输出的数据
函数返回值：
	返回数据(没用)
函数作者：WRH
创建时间：2021.04.21
修改时间：2021.04.21
****************************/
uint8_t SOFTSP0_ReadAndWrite(uint8_t data)
{
	uint8_t i = 0;
	uint8_t recv_data = 0XFF;
	for(i=0;i<8;i++)
	{
		SOFT_SCLK(0);
		if(data & 0x80)//高位先发
			SOFT_MOSI(1);
		else
			SOFT_MOSI(0);
		
		SOFT_SCLK(1);
		data<<=1;
	}
	return recv_data;
}



