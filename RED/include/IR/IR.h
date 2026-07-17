#ifndef _IR_H
#define _IR_H

#include <REGX52.H>
#include "../timer/timer.h"
#include "../Int0/Int0.h"

void IR_Init(void);
unsigned char IR_GetDataFlag(void);
unsigned char IR_GetRepeatFlag(void);
unsigned char IR_GetAddress(void);
unsigned char IR_GetCommand(void);

extern unsigned int IR_Time;
extern unsigned char IR_State;
extern unsigned char IR_Code_Index;
#endif

