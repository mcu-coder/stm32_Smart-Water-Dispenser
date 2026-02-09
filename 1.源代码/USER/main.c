#include "sys.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "math.h"
#include "delay.h"
#include "gpio.h"
#include "key.h"
#include "oled.h"
#include "usart.h"
#include "ds18b20.h"

/**********************************
变量定义
**********************************/
uint8_t key_num = 0;									//按键扫描标志位	
uint8_t flag_display = 0;							//显示界面标志位
uint32_t time_num = 0;								//10ms计时
short  temp_value = 0;									//温度值
u16  temp_max = 40;									  //温度最大值
u16  temp_min = 25;									  //温度最小值
extern uint8_t usart1_buf[256];				//串口1接收数组
char display_buf[32];									//显示缓存区
u8 flag_mode = 0;      //模式标志位
/**********************************
函数声明
**********************************/
void Key_function(void);							//按键函数
void Monitor_function(void);					//监测函数
void Display_function(void);					//显示函数
void Manage_function(void);						//处理函数


/****
*******	主函数 
*****/
int main(void)
{
  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); //配置中断优先分组
	Delay_Init();	    	 								//延时初始化	  
	Gpio_Init();		  									//IO初始化
	Key_Init();		  										//按键初始化
	Oled_Init();		  									//OLED初始化
	Oled_Clear_All();										//清屏
	Usart1_Init(9600);    							//串口1初始化
	
	while(1)
	{
		Key_function();										//按键函数
		Monitor_function();								//监测函数
		Display_function();								//显示函数
		Manage_function();								//处理函数

		time_num++;												//计时变量+1
		Delay_ms(10);
		if(time_num %10 == 0)
			LED_SYS = ~LED_SYS;
		if(time_num >= 5000)
		{
			time_num = 0;
		}
	}
}

/****
*******按键函数
*****/
void Key_function(void)
{
	key_num = Chiclet_Keyboard_Scan(0);		//按键扫描
	if(key_num != 0)											//有按键按下
	{
		switch(key_num)
		{
			 
			case 1:											      //按键1
				switch(flag_display)
				{
					case 0:									      //界面0：
						
					break;
					
					case 1:												//界面1：
						if(temp_max < 99)
							temp_max++;
					break;
					
					case 2:												//界面2：
						if(temp_min < temp_max)
							temp_min++;
					break;
					

					
					default:
					break;
				}
			break;
  

			default:
				
			break;
		}
	}
}

/****
*******监测函数
*****/
void Monitor_function(void)
{
	if(flag_display == 0)									//测量界面
	{
		if(time_num % 10 == 0)							//获取数据
		{
			temp_value = DS18B20_Get_Temp();
		}
		
		if(time_num % 50 == 0)							//发送数据
		{
			
			UsartPrintf(USART1,"温度：%d.%dC  \r\n",temp_value/10,temp_value%10);
			
		} 
	}
}

/****
*******显示函数
*****/
void Display_function(void)
{
	switch(flag_display)									//根据不同的显示模式标志位，显示不同的界面
	{
		case 0:									      			//界面0：
			Oled_ShowCHinese(1, 0, "温度：");
			sprintf(display_buf,"%d.%dC  ",temp_value/10,temp_value%10);				//显示温度的值
			Oled_ShowString(1, 6, display_buf);
		break;
		
		case 1:									      //界面0：
			Oled_ShowCHinese(1,0,"设置温度最大值");
			if(time_num % 5 == 0)
			{
				sprintf(display_buf,"%d  ",temp_max);
				Oled_ShowString(2, 7, display_buf);
			}
			if(time_num % 10 == 0)
			{
				Oled_ShowString(2, 7, "    ");
			}
		break;
		
		case 2:												//界面1：
			Oled_ShowCHinese(1,0,"设置温度最小值");
			if(time_num % 5 == 0)
			{
				sprintf(display_buf,"%d  ",temp_min);
				Oled_ShowString(2, 7, display_buf);
			}
			if(time_num % 10 == 0)
			{
				Oled_ShowString(2, 7, "    ");
			}
		break;
 
	}
}

/****
*******处理函数
*****/
void Manage_function(void)
{
	if(flag_display == 0)                  //测量界面
	{
		if(flag_mode == 0)					//自动模式
		{		
			if(temp_value < temp_min*10)
			{
				JR = 1;
			}
			else if(temp_value > temp_max*10)
			{
				JR = 0;
			}
			
			if(YW1 == 1) 
			{
				JS = 1;
			}
			if(YW2 ==0)
			{
				JS = 0;
			}
		}
	}
	else													         //设置界面
	{
		JS = 0;
		JR = 0;
	}
}

