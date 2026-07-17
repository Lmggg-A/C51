#include "Delay.h"

void func_Delay(unsigned int t)
{
    unsigned char i, j;
    while (t--)    //循环后--
    {
        i = 2;
        j = 239;
        do
        {
            while (--j);    //循环前--
        } while (--i);
    }
}