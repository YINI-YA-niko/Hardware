#include "stm32f10x.h"                  // Device header

void PWM_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
//	/*引脚复用，B10*/
//	GPIO_PinRemapConfig(GPIO_FullRemap_TIM2,ENABLE);
	
	GPIO_InitTypeDef   GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	/*选择时钟*/
	TIM_InternalClockConfig(TIM2);
	
	TIM_TimeBaseInitTypeDef Time_InitSturcture;
	Time_InitSturcture.TIM_ClockDivision = TIM_CKD_DIV1;
	Time_InitSturcture.TIM_CounterMode = TIM_CounterMode_Up;
	Time_InitSturcture.TIM_Period =100 -1;  			//CNT
	Time_InitSturcture.TIM_Prescaler = 36-1;			//PSC
	Time_InitSturcture.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2,&Time_InitSturcture);
	
	TIM_OCInitTypeDef Time_OCInitStructure;
	TIM_OCStructInit(&Time_OCInitStructure);
	Time_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; 
	Time_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;  
	Time_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;  
	Time_OCInitStructure.TIM_Pulse = 0;						//CCR
	TIM_OC4Init(TIM2,&Time_OCInitStructure);

	TIM_Cmd(TIM2,ENABLE);

}

void PWM_SetCompare(uint16_t CCR)
{
	/*设置CCR调整占空比*/
	TIM_SetCompare4(TIM2,CCR);
}
