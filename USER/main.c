#include "stm32f10x.h"
#include "gpio.h"
#include "usart.h"
#include "oled.h"
#include "tim.h"
#include "dht11.h"
#include "wifi.h"


//发布主题
u8 Pub_Topic[]="attributes";
//发布消息（发布报文的有效负载）
u8 Pub_Message[48];
u8 check_char[48];
int cnd=0,len=0;
u8 temp_humi_str[20];

int main(void)
{
	//中断优先级分组
	NVIC_SetPriorityGrouping(5);//抢占和次级各占2位
	LED_Config();
	KEY_Config();
	USART1_Config(115200);
	OLED_Config();
  OLED_ShowString(0, 0, (uint8_t *)"温度:   湿度:");  // 第1行显示温度和湿度
  OLED_ShowString(3, 0, (uint8_t *)"指示灯0状态:");   // 第3行显示指示灯初始状态
  OLED_ShowString(5, 0, (uint8_t *)"风机状态:");     // 第5行显示风机初始状态	
	BEEP_Config();
	UART_Init();//串口2初始化
	WIFI_Init();//WIFI模块初始化
	TIM3_3_Config(0);
  DHT11_Config();//看dht11时单独打开，其余屏蔽
	if(TCP_Init()==1) //wifi连接网络
	{
		USART1_SendStr((uint8_t *)"tcp ok",sizeof("tcp ok"));//wifi连接网络成功打印
	}
	while(1)
	{

		if(GPIOA->IDR & (0X1<<0))//判断按键WKUP是否按下
		{
			switch(cnd)
			{
				case 0:
					//构建PUBLISH报文
				 DHT11_Getdata(); //看dht11时单独打开，其余屏蔽
					sprintf((char *)Pub_Message,(const char *)"{\"Temp\":%2d,\"Humi\":%2d}",data[2],data[0]);
					sprintf((char *)temp_humi_str, (const char *)"温度:%2d 湿度:%2d", data[2], data[0]);
          OLED_ShowString(0, 0, temp_humi_str);
					len = MqttPublishData((char*)Pub_Topic,(char*)Pub_Message,strlen((char*)Pub_Message));
					USART1_SendStr((uint8_t *)"准备发送\r\n",sizeof("准备发送\r\n"));		
					USART1_SendStr((uint8_t *)"PUBLISH报文长度%d\r\n",len);
					char AT_BUF[27]={0};
					sprintf(AT_BUF,"%s%d","AT+CIPSEND=",len);
							//USART1_SendStr(AT_BUF,strlen(AT_BUF));
							//USART1_SendStr("\r\n",2);
					if(cmdAT ( AT_BUF, "OK", ">",strlen(AT_BUF) ))  
						cnd++;
				break;				
				case 1:
					USART1_SendStr((uint8_t *)"开始发送PUBLISH报文\r\n",sizeof("开始发送PUBLISH报文\r\n"));
					//发送PUBLISH报文
					if(cmdAT ( (char*)MQTT_SEND_RealtimeData, "SEND OK", NULL ,len)) 
					{ 
						USART1_SendStr((uint8_t *)"发布成功，请到服务器查看设备接收情况!\r\n",sizeof("发布成功，请到服务器查看设备接收情况!!\r\n"));
						cnd=0;
						DELAY_Nms(5000);
					}
				break;
				default:
					return 1;	
			}	
		}
		
		if(wifiRecvOver == 1)
		{
			USART1_SendStr(wifiRecvBuf,recvCnt);
			for(int i=0;i<recvCnt;i++)
			{
				if(wifiRecvBuf[i]!=0&&i<recvCnt-1)
					check_char[i]=wifiRecvBuf[i];
				else
					check_char[i]=0xff;
			}
			if(strstr((const char *)check_char,(const char *)"{\"Light0\":true}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr((uint8_t *)"\r\n",2);
				GPIOB->ODR &= ~(0x1<<5);//
				OLED_ShowString(3, 0,(uint8_t *) "指示灯0状态:开");
			}
			if(strstr((const char *)check_char,(const char *)"{\"Light0\":false}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr((uint8_t *)"\r\n",2);
				GPIOB->ODR |= (0x1<<5);//关灯
				OLED_ShowString(3, 0, (uint8_t *)"指示灯0状态:关");
			}
			if(strstr((const char *)check_char,(const char *)"{\"Light1\":true}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr((uint8_t *)"\r\n",2);
				GPIOE->ODR &= ~(0x1<<5);//开灯
			}
			if(strstr((const char *)check_char,(const char *)"{\"Light1\":false}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr((uint8_t *)"\r\n",2);
				GPIOE->ODR |= (0x1<<5);//关灯
			}
			if(strstr((const char *)check_char,(const char *)"{\"Alarm\":true}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr((uint8_t *)"\r\n",2);
				BEEP_On(1000);//报警
			}
			if(strstr((const char *)check_char,(const char *)"{\"Fan0\":true}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr((uint8_t *)"\r\n",2);
				TIM3->CR1 |= (0X1<<0);//开始计数
			TIM3->CCR3 = 5;//正向最大转速
				OLED_ShowString(5, 0, (uint8_t *)"风机状态:开"); 
			}
			if(strstr((const char *)check_char,(const char *)"{\"Fan0\":false}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr((uint8_t *)"\r\n",2);
				TIM3->CR1 |= (0X1<<0);//开始计数
			TIM3->CCR3 = 15;//停止转动
				OLED_ShowString(5, 0, (uint8_t *)"风机状态:关"); 
			}
			
			
			if(strstr((const char *)check_char,(const char *)"{\"Fan1\":true}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr((uint8_t *)"\r\n",2);
				TIM3->CR1 |= (0X1<<0); // 启动定时器
				TIM3->CCR3 = 25; // Fan1反向转动（25为示例值，需根据实际硬件校准）
				OLED_ShowString(5, 8, (uint8_t *)"风扇1状态:开"); // 显示Fan1状态
			}
			if(strstr((const char *)check_char,(const char *)"{\"Fan1\":false}"))
			{
				USART1_SendStr(wifiRecvBuf,recvCnt);
				USART1_SendStr((uint8_t *)"\r\n",2);
				TIM3->CR1 |= (0X1<<0); // 启动定时器
				TIM3->CCR3 = 15; // Fan1停止（与Fan0停止值一致）
				OLED_ShowString(5, 8, (uint8_t *)"风扇1状态:关"); // 显示Fan1状态
			}
			
			memset(wifiRecvBuf,0,recvCnt);
			recvCnt=0;
			wifiRecvOver = 0;
		}
		
	}
}
