#ifndef __BUZZER_H__
#define __BUZZER_H__ 

#include <REGX52.H>
#include "../timer/timer.h"
#include "../Delay/Delay.h"

sbit BUZZER = P2^5;

void Buzzer_Delay500us(void);

void Buzzer_Init(void);
void Buzzer_tip(unsigned int ms);
void Buzzer_Play(void);

extern unsigned char FreqSelect;
extern unsigned int FreqTable[];

#endif