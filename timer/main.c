#include <REGX52.H>
#include "include/timer/timer.h"
#include "include/key/key.h"
#include "include/LCD1602/LCD1602.h"

unsigned char  key_Num;
unsigned char  key_flag = 0;

unsigned char  hh = 0;
unsigned char  mm = 0;
unsigned char  ss = 0;

void func_KeyCtrlRunningLight(void);
void func_TimerShow(void);

void main(void) { 

    Timer0_init();
    LCD_Init();
    P2 = ~0x01; // 初始化P2口为0x00
    while (1) {
        // 1.按键控制流水灯的方向
        // func_KeyCtrlRunningLight();
        
        // 2.定时器时钟显示
        func_TimerShow();
    }
}

void func_KeyCtrlRunningLight(void)
{ 
    key_Num = Key_GetState();
    if (key_Num)
    {
        if (key_Num == KEY_BIT_1)
        {
            key_flag = 1;
        }
        if (key_Num == KEY_BIT_2)
        {
            key_flag = 2;
        }
        if (key_Num == KEY_BIT_3)
        {
            key_flag = 3;
        }
        if (key_Num == KEY_BIT_4)
        {
            key_flag = 4;
        }
        LCD_ShowNum(2, 1, key_flag, 2);
    }
}

void func_TimerShow(void)
{
    LCD_ShowNum(1, 1, hh, 2);
    LCD_ShowChar(1, 3, ':'); 
    LCD_ShowNum(1, 4, mm, 2);
    LCD_ShowChar(1, 6, ':');
    LCD_ShowNum(1, 7, ss, 2);
}