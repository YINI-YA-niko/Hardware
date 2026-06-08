#include "stm32f10x.h"                  // Device header
#include "AD.h"
#include "Timer.h"
#include "math.h"


// 非阻塞采样相关变量
volatile uint8_t  mq2_sample_count = 0;
volatile uint16_t mq2_sum = 0;
volatile uint8_t  mq2_data_ready = 0;

float MQ2_GetData_PPM(uint16_t sum)
{
	float	tempData=sum/10.0f;
	float Vol = (tempData*5.0/4096.0f);
	if(Vol < 0.01f) Vol = 0.01f;   // 防止除零
	float RS = (5.0f - Vol) / (Vol * 0.5f);
	float R0=6.64;
	
	float ppm = pow(11.5428*R0/RS, 0.6549f);
	
	return ppm;
}

void MQ2_Update(void)
{
	static uint32_t last_tick;

	// 如果上一次数据还没被处理，直接返回
   if (mq2_data_ready)
    return;

	
	if(sys_tick-last_tick>=5)
	{
		last_tick=sys_tick;
		mq2_sample_count++;
		mq2_sum+=AD_Value[1];
		if(mq2_sample_count>=10)
		{
			mq2_data_ready=1;
		}
	}
}
