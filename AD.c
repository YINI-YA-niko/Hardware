#include "stm32f10x.h"                  // Device header
volatile uint16_t AD_Value[2];
void AD_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);  //GPIOA 		ENBALE
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);		//ADC1			ENBALE
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);											//PCLK2			ENABLE	选择时钟6分频，ADCCLK = 72MHz / 6 = 12MHz
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);			//DMA配合AD多通道连续扫描
	
	/*SENSOR引脚配置，模拟输入*/
	GPIO_InitTypeDef   GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);	//规则组序列1的位置，配置为通道4
	ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 2, ADC_SampleTime_55Cycles5);	//规则组序列2的位置，配置为通道1
//	ADC_RegularChannelConfig(ADC1, ADC_Channel_3, 3, ADC_SampleTime_55Cycles5);	//规则组序列3的位置，配置为通道2

	/*ADC初始化*/
	ADC_InitTypeDef ADC_InitStructure;
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
	ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
	ADC_InitStructure.ADC_NbrOfChannel = 2;
	ADC_InitStructure.ADC_ScanConvMode =ENABLE;
	ADC_Init(ADC1,&ADC_InitStructure);
	
	/*DMA初始化*/
	DMA_InitTypeDef DAM_InitStructure;
	DAM_InitStructure.DMA_PeripheralBaseAddr =(uint32_t)&ADC1->DR;
	DAM_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;	//16位的ADCDR
	DAM_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;						//外设地址自增，选择失能，始终以ADC数据寄存器为源
  DAM_InitStructure.DMA_MemoryBaseAddr = (uint32_t)AD_Value;									
	DAM_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;					//存储器数据宽度，选择半字，与源数据宽度对应
	DAM_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;											//存储器地址自增，选择使能，每次转运后，数组移到下一个位置
	DAM_InitStructure.DMA_BufferSize = 2;																				
	DAM_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;													//外设到存储器			
	DAM_InitStructure.DMA_M2M = DMA_M2M_Disable;
	DAM_InitStructure.DMA_Mode = DMA_Mode_Circular;
	DAM_InitStructure.DMA_Priority = DMA_Priority_Medium;
	DMA_Init(DMA1_Channel1,&DAM_InitStructure);
	
	/*DMA和ADC使能*/
	DMA_Cmd(DMA1_Channel1,ENABLE);
	ADC_DMACmd(ADC1,ENABLE);
	ADC_Cmd(ADC1,ENABLE);
	
	/*校准*/
	ADC_ResetCalibration(ADC1);
	while (ADC_GetResetCalibrationStatus(ADC1) == SET);
	ADC_StartCalibration(ADC1);
	while(ADC_GetCalibrationStatus(ADC1) == SET);
	
	ADC_SoftwareStartConvCmd(ADC1,ENABLE);																			//软件触发ADC开始工作，由于ADC处于连续转换模式，故触发一次后ADC就可以一直连续不断地工作
}
