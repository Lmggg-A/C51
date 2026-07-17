#include "OneWire.h"

unsigned char OneWire_Init(void)
{
    unsigned char i;
    unsigned char AckBit;
    EA=0;          // 关总中断
    OneWire_DQ = 1;     // Set as input
    OneWire_DQ = 0;     // Pull low
    i = 230;while (--i);    // 延时500us
    OneWire_DQ = 1;     // Release bus
    i = 32;while (--i);    // 延时70us
    AckBit = OneWire_DQ; // Read presence pulse
    i = 230;while (--i);    // 延时500us
    EA=1;          // 开总中断
    return AckBit;

}

void OneWire_SendBit(unsigned char onebit)
{
    unsigned char i;
    EA=0;          // 关总中断
    OneWire_DQ = 0;     // Set as output
    i = 4;while (--i);  // 延时10us
    OneWire_DQ = onebit; // Write bit
    i = 22;while (--i);  // 延时50us
    OneWire_DQ = 1; // Set high
    EA=1;          // 开总中断
}

void OneWire_SendByte(unsigned char byte)
{
    unsigned char i;
    for (i = 0; i < 8; i++)
    {
        OneWire_SendBit(byte & (0x01<<i));
    }
}

unsigned char OneWire_ReadBit(void)
{
    unsigned char i;
    unsigned char result;
    EA=0;          // 关总中断
    OneWire_DQ = 0;     // Set as output
    i = 2;while (--i);  // 延时5us
    OneWire_DQ = 1; // Write bit
    i = 2;while (--i);  // 延时5us
    result = OneWire_DQ; // Read bit
    i = 22;while (--i);  // 延时50us
    EA=1;          // 开总中断
    return result;
}

unsigned char OneWire_ReadByte(void)
{ 
    unsigned char i, byte = 0x00;
    for (i = 0; i < 8; i++)
    {
        if (OneWire_ReadBit())
        {
            byte |= (0x01 << i);
        }
    }
    return byte;
}