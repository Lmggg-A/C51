#ifndef __AT24C02_H__
#define __AT24C02_H__

#include <REGX52.H>
#include "../I2C/I2C.h"

void AT24C02_WriteByte(unsigned char address, unsigned char dat);
unsigned char AT24C02_ReadByte(unsigned char address);

#endif