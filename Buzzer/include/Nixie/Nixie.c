#include "Nixie.h"
#include "../Delay/Delay.h"

unsigned char arr_Digital[] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f};

void Nixie_Init(void)
{
    // 初始化
    P0 = 0x00;
}

void Nixie_Display(unsigned char pos, unsigned char num)
{
    switch (pos)
    {
        case 1:
            P2_4 = 0;
            P2_3 = 0;
            P2_2 = 0;
            break;
        case 2:
            P2_4 = 0;
            P2_3 = 0;
            P2_2 = 1;
            break;
        case 3:
            P2_4 = 0;
            P2_3 = 1;
            P2_2 = 0;
            break;
        case 4:
            P2_4 = 0;
            P2_3 = 1;
            P2_2 = 1;
            break;
        case 5:
            P2_4 = 1;
            P2_3 = 0;
            P2_2 = 0;
            break;
        case 6:
            P2_4 = 1;
            P2_3 = 0;
            P2_2 = 1;
            break;
        case 7:
            P2_4 = 1;
            P2_3 = 1;
            P2_2 = 0;
            break;
        case 8:
            P2_4 = 1;
            P2_3 = 1;
            P2_2 = 1;
            break;
        default:
            //return;
            break;
    
    }
    P0 = arr_Digital[num];
    func_Delay(1);      // 保证数码管稳定显示
    // P0 = 0x00;        // 关闭数码管，防止重影
}