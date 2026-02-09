
#ifndef __GPIO_H
#define __GPIO_H


/**********************************
包含头文件
**********************************/
#include "sys.h"


/**********************************
重定义关键词
**********************************/
#define LEDS_GPIO_PORT                GPIOC        	//最小系统LED
#define LEDS_GPIO_PIN                 GPIO_Pin_13
#define LED_SYS                       PCout(13)

#define BEEP_PORT                     GPIOB					//蜂鸣器引脚
#define BEEP_PIN                      GPIO_Pin_1
#define BEEP 									    		PBout(1)

#define LED_PORT                      GPIOB					//LED灯引脚
#define LED_PIN                       GPIO_Pin_0
#define LED 									    		PBout(0)

#define IRED_GPIO_PORT                GPIOB					//红外触发引脚
#define IRED_GPIO_PIN                 GPIO_Pin_15
#define IRED                          PBin(15)

#define YW1_GPIO_PORT                GPIOB					//液位触发引脚
#define YW1_GPIO_PIN                 GPIO_Pin_12
#define YW1                          PBin(12)


#define YW2_GPIO_PORT                GPIOB					//红外触发引脚
#define YW2_GPIO_PIN                 GPIO_Pin_13
#define YW2                          PBin(13)

#define JR_GPIO_CLK                 RCC_APB2Periph_GPIOA				//电磁锁控制引脚
#define JR_PORT                     GPIOA
#define JR_PIN                      GPIO_Pin_7
#define JR 									    		PAout(7)

#define JS_GPIO_CLK                 RCC_APB2Periph_GPIOA				//电磁锁控制引脚
#define JS_PORT                     GPIOA
#define JS_PIN                      GPIO_Pin_6
#define JS 									    		PAout(6)

/**********************************
函数声明
**********************************/
void Gpio_Init(void);																//GPIO初始化


#endif

