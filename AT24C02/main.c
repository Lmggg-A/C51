
#include <REGX52.H>
#include "include/LCD1602/LCD1602.h"
#include "include/Delay/Delay.h"
#include "include/key/key.h"
#include "include/AT24C02/AT24C02.h"
#include "include/Nixie/Nixie.h"
#include "include/timer/timer.h"

void Key_AT24C02(void);

unsigned char keyNum;
// unsigned char number;
unsigned char Minute, Second, mSec;
unsigned char RunFlag;
void main()
{

    Nixie_Init();
    Timer0_init();
    while (1)
    {
        keyNum = Key_GetNumber();
        if (keyNum == 1)
        {
            RunFlag = !RunFlag;
        }
        if (keyNum == 2)
        {
            Minute = 0;
            Second = 0;
            mSec = 0;
        }
        if (keyNum == 3)
        {
            AT24C02_WriteByte(0, Minute);
            func_Delay(5);
            AT24C02_WriteByte(10, Second);
            func_Delay(5);
            AT24C02_WriteByte(20, mSec);
            func_Delay(5);
        }
        if (keyNum == 4)
        {
            Minute = AT24C02_ReadByte(0);
            Second = AT24C02_ReadByte(10);
            mSec = AT24C02_ReadByte(20);
        }
        
        Nixie_SetBuf(1, Minute/10);
        Nixie_SetBuf(2, Minute%10);
        Nixie_SetBuf(3, 11);
        Nixie_SetBuf(4, Second/10);
        Nixie_SetBuf(5, Second%10);
        Nixie_SetBuf(6, 11);
        Nixie_SetBuf(7, mSec/10);
        Nixie_SetBuf(8, mSec%10);
        // Nixie_Display(1, last_Number);
        // Key_AT24C02();
    }
}

// 示例1：按键控制AT24C02，存储和读取数据
// void Key_AT24C02(void)
// {
//     keyNum = Key_GetNumber();
//     if (keyNum == 1)
//     {
//         number++;
//         // LCD_ShowNum(1, 1, number, 5);
//     }
//     if (keyNum == 2)
//     {
//         number--;
//         // LCD_ShowNum(1, 1, number, 5);
//     }
//     if (keyNum == 3)
//     {
//         AT24C02_WriteByte(0x00, number%256);
//         func_Delay(5);
//         AT24C02_WriteByte(0x01, number/256);
//         func_Delay(5);
//         LCD_ShowString(2, 1, "Write OK");
//         func_Delay(1000);
//         LCD_ShowString(2, 1, "        ");
//     }
//     if (keyNum == 4)
//     {
//         number = AT24C02_ReadByte(0x00);
//         number += AT24C02_ReadByte(0x01)*256;
//         // LCD_ShowNum(1, 1, number, 5);
//         LCD_ShowString(2, 1, "Read OK");
//         func_Delay(1000);
//         LCD_ShowString(2, 1, "       ");
//     }
// }