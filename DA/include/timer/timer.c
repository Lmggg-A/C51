#include "timer.h"

unsigned char Timer_flag = 0;
unsigned char Counter = 0;
unsigned char Compare = 0;

sbit DJ_port = P1^0;  // 电机控制端口

void Timer0_init(void)  //1毫秒@11.0592MHz
{	
    TMOD &= 0xF0;		//设置定时器模式
	TMOD |= 0x01;		//设置定时器模式

	// TL0 = 0x66;		//设置定时初值      // 1ms@11.0592MHz
	// TH0 = 0xFC;		//设置定时初值

    TL0 = 0xA4;		//设置定时初值          // 100us@11.0592MHz
	TH0 = 0xFF;		//设置定时初值

	TF0 = 0;		//清除TF0标志
	TR0 = 1;		//定时器0开始计时

    EA = 1;   //开总中断
    ET0 = 1;  //开定时器0中断
    PT0 = 0;  //定时器0中断优先级最低
}


void Timer0_Routine(void) interrupt 1
{
    static unsigned int temp1;
    // static unsigned char i = 0;
    TL0 = 0xA4;		//设置定时初值
	TH0 = 0xFF;		//设置定时初值

    temp1++;
    if (temp1 >= 10)
    {
        temp1 = 0;
        Key_Routine();
    }

    // PWM
    Counter++;
    Counter%=100;
    if (Counter > Compare)
    {
        DJ_port = 1;
    }
    else
    {
        DJ_port = 0;
    }
    
    // 5、定时器状态切换
    // temp2++;
    // if (temp2 >= 2)
    // {
    //     temp2 = 0;
    //     Nixie_Routine();
    // }
    // temp3++;
    // if (temp3 >= 10)
    // {
    //     temp3 = 0;
    //     if (RunFlag)
    //     {
    //         // 2、定时器计时
    //         mSec++;
    //         if (mSec >= 100)
    //         {
    //             mSec = 0;
    //             Second++;
    //             if (Second >= 60)
    //             {
    //                 Second = 0;
    //                 Minute++;
    //             }
    //         }
    //     }
    // }
    

    // 显示
    // LCD_ShowNum(1, 1, number, 5);

    // 4、蜂鸣器播放
    // if (FreqTable[FreqSelect] != 0)
    // {
    //     TL0 = FreqTable[FreqSelect] % 256;
    //     TH0 = FreqTable[FreqSelect] / 256;

    //     BUZZER = !BUZZER;
    // }

    // 程序示例
    // temp++;
    // if (temp >= 500)
    // {
    //     temp = 0;

    //     // 1、蜂鸣器播放


    //     // 定时器状态切换
    //     // if (Timer_flag)
    //     // {
    //     //     Timer_flag = 0;
    //     // }
    //     // else
    //     // {
    //     //     Timer_flag = 1;
    //     // }
        
    

    //     // 3、流水灯及方向控制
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