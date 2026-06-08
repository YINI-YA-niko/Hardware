#ifndef __MQ2_H
#define	__MQ2_H


// 非阻塞采样相关变量
extern volatile uint8_t  mq2_sample_count;
extern volatile uint16_t mq2_sum;
extern volatile uint8_t  mq2_data_ready;

float MQ2_GetData_PPM(uint16_t sum);
void MQ2_Update(void);

#endif

