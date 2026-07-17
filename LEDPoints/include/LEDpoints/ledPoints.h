#ifndef __LEDPOINTS_H
#define __LEDPOINTS_H

#include <REGX52.H>
#include "../Delay/delay.h"
// Define pins for 74HC595
// ^ 为c51单片机的位寻址符号
sbit RCK = P3^5; // Register Clock Pin
sbit SCK = P3^6; // Serial Clock Pin    
sbit SER = P3^4; // Serial Data Input Pin

void _74HC595_Init();
void _74HC595_WriteByte(unsigned char byte);

void ledPoints_colScan(unsigned char *ledPoints_col);


#endif// __LEDPOINTS_H
