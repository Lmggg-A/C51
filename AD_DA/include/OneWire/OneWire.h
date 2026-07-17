#ifndef __ONEWIRE_H__
#define __ONEWIRE_H__ 

#include <REGX52.H>

sbit OneWire_DQ = P3^7;

unsigned char OneWire_Init(void);
void OneWire_SendBit(unsigned char onebit);
unsigned char OneWire_ReadBit(void);
void OneWire_SendByte(unsigned char byte);
unsigned char OneWire_ReadByte(void);

#endif// __ONEWIRE_H__