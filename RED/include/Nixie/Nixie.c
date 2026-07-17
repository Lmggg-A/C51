#include "Nixie.h"
#include "../Delay/Delay.h"

unsigned char arr_Buf[9] = {0, 10, 10, 10, 10, 10, 10, 10, 10};

unsigned char arr_Digital[] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f, 0x00, 0x40};

void Nixie_Init(void)
{
    // 初始化
    P0 = 0x00;
}

void Nixie_SetBuf(unsigned char pos, unsigned char num)
{
    arr_Buf[pos] = num;
}

void Nixie_Display(unsigned char pos, unsigned char num)
{
    P0 = 0x00;        // 关闭数码管，防止重影
    switch (pos)
    {
        case 8:
            P2_4 = 0;
            P2_3 = 0;
            P2_2 = 0;
            break;
        case 7:
            P2_4 = 0;
            P2_3 = 0;
            P2_2 = 1;
            break;
        case 6:
            P2_4 = 0;
            P2_3 = 1;
            P2_2 = 0;
            break;
        case 5:
            P2_4 = 0;
            P2_3 = 1;
            P2_2 = 1;
            break;
        case 4:
            P2_4 = 1;
            P2_3 = 0;
            P2_2 = 0;
            break;
        case 3:
            P2_4 = 1;
            P2_3 = 0;
            P2_2 = 1;
            break;
        case 2:
            P2_4 = 1;
            P2_3 = 1;
            P2_2 = 0;
            break;
        case 1:
            P2_4 = 1;
            P2_3 = 1;
            P2_2 = 1;
            break;
        default:
            //return;
            break;
    
    }
    P0 = arr_Digital[num];
}

void Nixie_Routine(void)
{
    static unsigned char i = 1;
    Nixie_Display(i, arr_Buf[i]);
    i++;
    if (i>=9) i = 1;
    
}