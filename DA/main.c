#include    <REGX52.H>
#include    "include/timer/timer.h"
#include    "include/key/key.h"
#include    "include/Nixie/nixie.h"

sbit LED = P2^0;  // Define LED connected to P2.0

unsigned char KeyNum = 0;
void breath_led();

void delay(unsigned int t)
{
    while (t--)
    {
        
    }
}

// 呼吸灯效果实现
// void breath_led();
void main() 
{
    unsigned char cnt = 0;
    Compare = 0;
    Timer0_init();
    while (1)
    {
        // 呼吸灯
        // breath_led();

        // 电机按键调速
        KeyNum = Key_GetNumber();
        if (KeyNum == KEY_BIT_1)
        {
            if (cnt >= 5) cnt %= 5;
            Compare = cnt * 25;
            cnt++;
        }
        Nixie_Display(1, cnt);

    }

}


void breath_led()
{
    unsigned char Time,i;
    for (Time = 0; Time < 100; Time++)
    {
        for ( i = 0; i < 10; i++)
        {
            LED = 1;
            delay(Time);
            LED = 0;
            delay(100-Time);
        }
    }
    for (Time = 100; Time > 0; Time--)
    {
        for ( i = 0; i < 10; i++)
        {
            LED = 1;
            delay(Time);
            LED = 0;
            delay(100-Time);
        }
    }
}