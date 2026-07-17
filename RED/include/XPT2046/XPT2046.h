#ifndef __XPT2046_H
#define __XPT2046_H

#include <REGX52.H>

#define XPT2046_XP_8          0x9C // 读取X
#define XPT2046_YP_8          0xDC // 读取Y
#define XPT2046_VBAT_8        0xAC // 读取电池电压
#define XPT2046_AUX_8         0xEC // 读取AUX


#define XPT2046_XP_12          0x94 // 读取X
#define XPT2046_YP_12          0xD4 // 读取Y
#define XPT2046_VBAT_12        0xA4 // 读取电池电压
#define XPT2046_AUX_12         0xE4 // 读取AUX


unsigned int XPT2046_ReadData(unsigned char command);



#endif // __XPT2046_H