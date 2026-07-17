#ifndef __TIMER_H__
#define __TIMER_H__

#include <REGX52.H>
#include "../key/key.h"
#include "../Nixie/Nixie.h"
#include "../LCD1602/LCD1602.h"

void Timer0_init(void);
void Timer0_Routine(void);

extern unsigned char Timer_flag;

// extern unsigned char key1_flag;
// extern unsigned char key2_cnt;
// extern unsigned char key3_flag;
// extern unsigned char key4_flag;

extern unsigned char Minute;
extern unsigned char Second;
extern unsigned char mSec;

extern unsigned char RunFlag;

extern unsigned char Compare;
// extern unsigned char number;

#endif