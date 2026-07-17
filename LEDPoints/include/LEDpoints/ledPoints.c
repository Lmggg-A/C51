#include "ledPoints.h"

void _74HC595_Init()
{
    RCK = 0;
    SCK = 0;
}

void _74HC595_WriteByte(unsigned char byte)
{
    unsigned char i;
    for (i = 0; i < 8; i++)
    {
        SER = byte & (0x80 >> i);
        SCK = 1;
        SCK = 0;
    }
    RCK = 1;
    RCK = 0;
}

void ledPoints_colScan(unsigned char *ledPoints_col)
{
    unsigned char i;
    for (i = 0; i < 8; i++)
    {
        _74HC595_WriteByte(ledPoints_col[i]);
        P0 = ~(0x80 >> i);
        func_Delay(1);
        P0 = 0xFF;
    }
}