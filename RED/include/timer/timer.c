#include "timer.h"

unsigned char Timer_flag = 0;
unsigned int Counter = 0;
unsigned char Compare = 0;

sbit DJ_port = P1^0;  // 电机控制端口

void Timer0_init(void)  //1毫秒@11.0592MHz
{	
    TMOD &= 0xF0;		//设置定时器模式
	TMOD |= 0x01;		//设置定时器模式

	// TL0 = 0x66;		//设置定时初值      // 1ms@11.0592MHz
	// TH0 = 0xFC;		//设置定时初值

    // TL0 = 0xA4;		//设置定时初值          // 100us@11.0592MHz
	// TH0 = 0xFF;		//设置定时初值

    TL0 = 0;
    TH0 = 0;		//设置定时初值

	TF0 = 0;		//清除TF0标志
	TR0 = 0;		//定时器0不计时
}

void Timer0_setCounter(unsigned int value)
{
    TH0 = value / 256; // 设置高8位
    TL0 = value % 256; // 设置低8位
}

unsigned int Timer0_getCounter(void)
{
    Counter = (TH0 << 8) | TL0; // 读取计数值
    return Counter;
}

void Timer0_run(unsigned char RunFlag)
{
    TR0 = RunFlag; // 启/停定时器0
}