#include <reg52.h>
#include "include\LCD1602\LCD1602.h"
#include "include\Delay\Delay.h"

unsigned int cnt = 0;

void main()
{
    LCD_Init();
    //LCD1602_Test
    // LCD_ShowNum(1,1,234,3);
    // LCD_ShowString(2,1,"World!");
    // LCD_ShowHexNum(1,5,0xF5,2);
    // LCD_ShowChar(1,8,'S');
    // LCD_ShowSignedNum(1,10,-123,3);
    // LCD_ShowBinNum(2,1,0XF3,8);

    while (1)
    {
        cnt++;
        func_Delay(1000);
        LCD_ShowNum(1,1,cnt,5);
    }
     
}