#ifndef __Key_H__
#define __Key_H__

extern volatile uint8_t Keynum;
void Key_Init(void);
uint8_t Key_Get(void);
void Key_Update(void);

#endif
