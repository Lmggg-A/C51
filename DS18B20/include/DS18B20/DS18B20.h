#ifndef __DS18B20_H__
#define __DS18B20_H__ 

#include <REGX52.H>
#include "OneWire/OneWire.h"

// DS18B20 ROM 命令定义
#define DS18B20_Read_ROM        0x33
#define DS18B20_Match_ROM       0x55
#define DS18B20_Skip_ROM        0xCC
#define DS18B20_Search_ROM      0xF0
#define DS18B20_Alarm_Search    0xEC

// DS18B20 功能命令定义
#define DS18B20_Convert_T           0x44
#define DS18B20_Read_Scratchpad     0xBE
#define DS18B20_Write_Scratchpad    0x4E
#define DS18B20_Copy_Scratchpad     0x48
#define DS18B20_Recall_E2           0xB8
#define DS18B20_Read_Power_Supply   0xB4

void DS18B20_ConvertT(void);
float DS18B20_ReadT(void);

#endif// __DS18B20_H__