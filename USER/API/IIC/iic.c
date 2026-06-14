#include "iic.h"


/*
函数功能：IIC初始化
函数作者：WRH
备注：
PB15----SCL----通用推挽输出
PG9-----SDA----通用推挽输出
PG10----GND----通用推挽输出
*/
void IIC_Config(void)
{
	//时钟使能
	RCC->APB2ENR |= (0x1<<3);//GPIOB
	RCC->APB2ENR |= (0x1<<8);//GPIOG
	//GPIO配置
	GPIOG->CRH &= ~(0XFF<<4);
	GPIOG->CRH |= (0X33<<4);
	GPIOB->CRH &= ~(0XF<<28);
	GPIOB->CRH |= (0X3<<28);
	
}

/*
函数功能：IIC起始条件
函数作者：WRH
备注：
起始条件：在时钟线高电平时，数据线由高转低
*/
void IIC_Start(void)
{
	SCL_OUT(0);//低电平数据线可以变化
	SDA_SEND;//切为输出模式
	DELAY_Nus(5);
	//起始信号
	SDA_OUT(1);
	SCL_OUT(1);
	DELAY_Nus(5);
	SDA_OUT(0);
	DELAY_Nus(5);
	SCL_OUT(0);//时钟线开始工作	
}

/*
函数功能：IIC停止条件
函数作者：WRH
备注：
停止条件：在时钟线高电平时，数据线由低转高
*/
void IIC_STOP(void)
{
	SCL_OUT(0);//低电平数据线可以变化
	SDA_SEND;//切为输出模式
	DELAY_Nus(5);
	//停止信号
	SCL_OUT(1);
	SDA_OUT(0);
	DELAY_Nus(5);
	SDA_OUT(1);
}


/*
函数功能：IIC发送一个字节
函数作者：WRH
备注：
8位数据宽度，高位先发
时钟线低电平时，数据线发送；时钟线高电平时，数据线接收
*/
void IIC_Send(uint8_t data)
{
	SDA_SEND;//切换为输出模式
	int i=8;
	while(i--)
	{
		SCL_OUT(0);
		if(data&0x80)//判断发送的内容
		{
			SDA_OUT(1);
		}
		else
		{
			SDA_OUT(0);	
		}
		data = data<<1;
		DELAY_Nus(2);
		SCL_OUT(1);
		DELAY_Nus(2);//等待接收方接收
	}
	SCL_OUT(0);
}

/*
函数功能：IIC接收一个字节
函数作者：WRH
备注：
8位数据宽度，高位先发
时钟线低电平时，数据线发送；时钟线高电平时，数据线接收
*/
uint8_t IIC_Recv(void)
{
	SDA_RECV;//确保数据线模式为接收模式
	uint8_t recv=0;
	int i=8;
	while(i--)
	{
		SCL_OUT(0);
		DELAY_Nus(2);//等发送方数据到达
		SCL_OUT(1);
		if(SDA_IN)
		{
			recv |= (0x1<<i);	
		}
		else
		{
			recv &= ~(0x1<<i);	
		}
		DELAY_Nus(2);	
	}
	SCL_OUT(0);
	return recv;
}

/*
函数功能：SHT20响应
函数作者：WRH
备注：
IIC的响应用一位表示，1表示响应失败，0表示响应成功
*/
uint8_t SHT20_ACK(void)
{
	SDA_RECV;//确保模式为接收模式
	SCL_OUT(0);
	DELAY_Nus(2);//等待响应结果到达	
	SCL_OUT(1);
	if(SDA_IN)
	{
		DELAY_Nus(2);
		SCL_OUT(0);		
		return 1;	
	}
	else
	{
		DELAY_Nus(2);	
		SCL_OUT(0);
		return 0;
	}
}


/*
函数功能：主机响应
函数作者：WRH
备注：
IIC的响应用一位表示，1表示响应失败，0表示响应成功
*/
void Master_ACK(uint8_t ACK)
{
	SDA_SEND;
	SCL_OUT(0);
	if(ACK)
	{
		SDA_OUT(1);
	}
	else
	{
		SDA_OUT(0);
	}
	DELAY_Nus(2);
	SCL_OUT(1);
	DELAY_Nus(2);
	SCL_OUT(0);
}




/*
函数功能：OLED发送数据
函数作者：WRH
备注：
从机地址：0x80
写命令指令：0x00
写数据指令：0x40
mode:
1表示数据
0表示命令
*/
void OLED_Write(uint8_t data,uint8_t mode)
{
	IIC_Start();
	IIC_Send(0x78&0xfe);//确定从机地址，并设置方向为主机发送
	if(SHT20_ACK()==0)
	{
		if(mode)
			IIC_Send(0x40);
		else
			IIC_Send(0x00);
		if(SHT20_ACK()==0)
		{
			IIC_Send(data);
			if(SHT20_ACK()==0)
			{
				IIC_STOP();
			}	
		}
	}
}





