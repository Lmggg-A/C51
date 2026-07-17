#include "timer.h"

unsigned char Timer_flag = 0;

void Timer0_init(void)  //1毫秒@11.0592MHz
{	
    TMOD &= 0xF0;		//设置定时器模式
	TMOD |= 0x01;		//设置定时器模式

	TL0 = 0x66;		//设置定时初值
	TH0 = 0xFC;		//设置定时初值

	TF0 = 0;		//清除TF0标志
	TR0 = 1;		//定时器0开始计时

    EA = 1;   //开总中断
    ET0 = 1;  //开定时器0中断
    PT0 = 0;  //定时器0中断优先级最低
}


void Timer0_Routine(void) interrupt 1
{
    // static unsigned int temp = 0;
    // static unsigned char i = 0;
    // TL0 = 0x66;		//设置定时初值
	// TH0 = 0xFC;		//设置定时初值

    if (FreqTable[FreqSelect] != 0)
    {
        TL0 = FreqTable[FreqSelect] % 256;
        TH0 = FreqTable[FreqSelect] / 256;

        BUZZER = !BUZZER;
    }
    // temp++;
    // if (temp >= 500)
    // {
    //     temp = 0;

    //     // 蜂鸣器播放


    //     // 定时器状态切换
    //     // if (Timer_flag)
    //     // {
    //     //     Timer_flag = 0;
    //     // }
    //     // else
    //     // {
    //     //     Timer_flag = 1;
    //     // }
        
    //     // 定时器计时
    //     // ss++;
    //     // if (ss >= 60)
    //     // {
    //     //     ss = 0;
    //     //     mm++;
    //     //     if (mm >= 60)
    //     //     {
    //     //         mm = 0;
    //     //         hh++;
    //     //     }
    //     // }

    //     // 流水灯及方向控制
    //     // if (key_flag == 1)
    //     // {
    //     //     i++;
    //     //     if (i > 7) i = 0;
    //     //     P2 = ~(0x01 << i);
    //     // }
    //     // if (key_flag == 2)        
    //     // {
    //     //     if (i == 0){
    //     //         i = 7;
    //     //     }else{
    //     //         i--;
    //     //     }

    //     //     P2 = ~(0x01 << i);
    //     // }
    // }
}