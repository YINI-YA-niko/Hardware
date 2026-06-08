#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "Timer.h"

//强制每次读写都直接访问内存
volatile uint8_t Keynum;

//PB1,11
void Key_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1|GPIO_Pin_11;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
}

uint8_t Key_Get(void)
{
	uint8_t temp=0;
	__disable_irq();
	if(Keynum)
	{
		temp=Keynum;
		Keynum=0;
	}
	__enable_irq();
	return temp;

}

uint8_t Key_State(void)
{
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)==0)
	{
		return 1;
	}
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11)==0)
	{
		return 2;
	}
	return 0;
}

void Key_Update(void)
{
	static uint8_t previous,current;
	static uint32_t last_tick;
	if(sys_tick-last_tick>=20)
	{
		previous=current;
		current=Key_State();
		if(current==0&&previous!=0)
		{
			Keynum=previous;
		}
	}
	

}
