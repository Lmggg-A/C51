#include "DS18B20.h"

void DS18B20_ConvertT(void)
{
    OneWire_Init();
    OneWire_SendByte(DS18B20_Skip_ROM);
    OneWire_SendByte(DS18B20_Convert_T);
}

float DS18B20_ReadT(void)
{
    unsigned char i;
    unsigned char temp[9];
    float t;
    OneWire_Init();
    OneWire_SendByte(DS18B20_Skip_ROM);
    OneWire_SendByte(DS18B20_Read_Scratchpad);
    for(i=0;i<9;i++)
    {
        temp[i]=OneWire_ReadByte();
    }
    t=(float)((temp[1]<<8)+temp[0]);
    t=t/16.0;
    return t;
}