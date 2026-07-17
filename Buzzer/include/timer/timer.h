#ifndef __TIMER_H__
#define __TIMER_H__

#include <REGX52.H>
#include "../Buzzer/buzzer.h"

void Timer0_init(void);
void Timer0_Routine(void);

extern unsigned char Timer_flag;

extern unsigned char key1_flag;
extern unsigned char key2_cnt;
extern unsigned char key3_flag;
extern unsigned char key4_flag;

// extern unsigned char hh;
// extern unsigned char mm;
// extern unsigned char ss;

#endif