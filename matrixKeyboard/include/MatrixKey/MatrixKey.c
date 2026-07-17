#include "MatrixKey.h"

void MatrixKey_Init()
{
    //
}

unsigned char MatrixKey_GetKey()
{
    //
    unsigned char key = 0;
    unsigned char i;

    for (i = 0; i < 4; i++)
    {
        P1 = 0xFF; // Set all rows high
        if (i==0)P1_0 = 0;
        if (i==1)P1_1 = 0;
        if (i==2)P1_2 = 0;
        if (i==3)P1_3 = 0;

        if (P1_7 == 0)
        {
            func_Delay(20);
            while (P1_7 == 0);
            func_Delay(20);
            if (i==0)key = 4;
            if (i==1)key = 3;
            if (i==2)key = 2;
            if (i==3)key = 1;
        }
        if (P1_6 == 0)
        {
            func_Delay(20);
            while (P1_6 == 0);
            func_Delay(20);
            if (i==0)key = 8;
            if (i==1)key = 7;
            if (i==2)key = 6;
            if (i==3)key = 5;
        }
        if (P1_5 == 0)
        {
            func_Delay(20);
            while (P1_5 == 0);
            func_Delay(20);
            if (i==0)key = 12;
            if (i==1)key = 11;
            if (i==2)key = 10;
            if (i==3)key = 9;
        }
        if (P1_4 == 0)
        {
            func_Delay(20);
            while (P1_4 == 0);
            func_Delay(20);
            if (i==0)key = 16;
            if (i==1)key = 15;
            if (i==2)key = 14;
            if (i==3)key = 13;
        }
    }
    return key;
}