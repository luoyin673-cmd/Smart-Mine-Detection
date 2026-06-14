#include "dht11.h"

/*
函数功能：DHT11初始化
函数作者：WRH
备注：
PD9----DATA

*/
void DHT11_Config(void)
{
	//时钟初始化
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD,ENABLE);
	
}


/*
函数功能：DHT11数据获取
函数作者：WRH
备注：
		起始信号 微处理器把数据总线（ SDA）拉低一段时间至少 18ms（最大不得超过 30ms）， 通知传感器准备数据。
		响应信号 传感器把数据总线（ SDA）拉低 83μs，再接高 87μs 以响应主机的起始信号。
		数据格式 收到主机起始信号后，传感器一次性从数据总线（ SDA）串出 40 位数据，高位先出
		湿度 
				湿度高位为湿度整数部分数据，湿度低位为湿度小数部分数据
		温度
				温度高位为温度整数部分数据，温度低位为温度小数部分数据，且温度低位 Bit8 为 1 则表示负温度，否则
		为正温度
		校验位 校验位＝湿度高位+湿度低位+温度高位+温度低位
*/

uint8_t data[5]={0};
uint8_t DHT11_Getdata(void)
{
	int time=0;
	uint8_t i=0,j=0;
//	uint8_t data[5]={0};
	DATA_Out;
	DATA(1);
	DELAY_Nms(1000);
	DATA(0);
	DELAY_Nms(20);//起始信号：拉低一段时间至少 18ms
	DATA(1);
	DATA_In;
	DELAY_Nus(13);//等待响应
	//响应信号(传感器把数据总线（SDA）拉低 83μs，再接高 87μs)
	while(!(GPIOD->IDR & (0X1<<9)))
	{
		DELAY_Nus(1);
		time++;
		if(time>=88)
		{
			return 1;
		}
	}
	time=0;
	while(!!(GPIOD->IDR & (0X1<<9)))
	{
		DELAY_Nus(1);
		time++;
		if(time>=92)
		{
			return 2;
		}
	}
	time=0;
	//接收数据
	for(i=0;i<5;i++)
	{
		for(j=0;j<8;j++)
		{
			time=0;
			while(!(GPIOD->IDR & (0X1<<9)))
			{
				DELAY_Nus(1);
				time++;
				if(time>=58)
				{
					return 3;
				}
			}
			time=0;
			DELAY_Nus(30);
			data[i] = data[i]<<1;
			if(GPIOD->IDR & (0X1<<9))
			{
				data[i] |= (0x1<<0);
				while(GPIOD->IDR & (0X1<<9));
			}
			else 
			{
				data[i] &= ~(0x1<<0);
			}
			
		}
	}
	//打印数据
	if(data[4]==(data[3]+data[2]+data[1]+data[0]))
	{
		printf("湿度：%d\r\n",data[0]);
		printf("温度：%d\r\n",data[2]);	
	}
}
