#include "stm32f10x.h"                  // Device header
#include "Timer.h"

volatile uint8_t LED_Mode;
static uint16_t count;

//设置LED引脚为pA6，7
void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef   GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7|GPIO_Pin_6;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	GPIO_SetBits(GPIOA,GPIO_Pin_7|GPIO_Pin_6);
}

void LED1_ON(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_7);
}
void LED1_OFF(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_7);
}

void LED2_ON(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_6);
}
void LED2_OFF(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_6);
}

/*
补
模式0，off
模式1，闪烁
模式2，快闪
模式3，点闪
*/
void  LED_setmode(uint8_t Mode)
{
		LED_Mode=Mode;
		count=0;
		LED1_OFF();
}

void LED_Update(void)
{
	switch(LED_Mode)
	{
		case 0:
			LED1_OFF();
			count=0;
			break;
		
		case 1:
			if(++count<500)
			{LED1_ON();}
			else if(count<1000)
			{LED1_OFF();}
			else
			{count=0;}
			break;
			
		case 2:
			if(++count<50)
			{LED1_ON();}
			else if(count<100)
			{LED1_OFF();}
			else
			{count=0;}
			break;
			
		case 3:
			if(++count<100)
			{LED1_ON();}
			else if(count<1000)
			{LED1_OFF();}
			else
			{count=0;}
			break;
			
		default:
			LED1_OFF();
			count=0;
			break;
	}
}
