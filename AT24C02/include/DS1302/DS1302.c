#include "DS1032.h"

sbit DS1302_SCLK = P3^6;  // DS1302 Serial Clock Pin
sbit DS1302_IO = P3^4;  // DS1302 Serial Data Pin
sbit DS1302_CE = P3^5;  // DS1302 Chip Enable Pin

// DS1302_Time
unsigned char DS1302_Time[7] = { 50, 59, 23, 28, 2, 2, 03 }; // 秒 分 时 日 月 星期 年

void DS1302_Init(void)
{
	DS1302_CE = 0;
	DS1302_SCLK = 0;
}

void DS1302_WriteByte(unsigned char Command, unsigned char number)
{
	unsigned char i;
    DS1302_CE = 1;

    for ( i = 0; i < 8; i++)
    {
        DS1302_IO = Command & (0x01 << i);
        DS1302_SCLK = 1;
        DS1302_SCLK = 0;
    }
    for ( i = 0; i < 8; i++)
    {
        DS1302_IO = number & (0x01 << i);
        DS1302_SCLK = 1;
        DS1302_SCLK = 0;
    }

    DS1302_CE = 0;
}

unsigned char DS1302_ReadByte(unsigned char Command)
{
	unsigned char i;
    unsigned char res = 0x00;
    DS1302_CE = 1;
    Command |= 0x01;        //读

    for ( i = 0; i < 8; i++)
    { 
        DS1302_IO = Command & (0x01 << i);
        DS1302_SCLK = 0;
        DS1302_SCLK = 1;
    }
    for ( i = 0; i < 8; i++)
    {
        DS1302_SCLK = 0;
        DS1302_SCLK = 1;
        if (DS1302_IO)  res |= (0x01 << i);
    }
    
    DS1302_CE = 0;
    DS1302_IO = 0; // Set IO to low after reading

    res = DS1302_BCDToDec(res);
    return res;
}

void DS1302_SetTime()
{
    DS1302_WriteByte(DS1302_WP, 0x00); // Disable write protection
    DS1302_WriteByte(DS1302_SECOND, DS1302_DecToBCD(DS1302_Time[0]));
    DS1302_WriteByte(DS1302_MINUTE, DS1302_DecToBCD(DS1302_Time[1]));
    DS1302_WriteByte(DS1302_HOUR, DS1302_DecToBCD(DS1302_Time[2]));
    DS1302_WriteByte(DS1302_DATE, DS1302_DecToBCD(DS1302_Time[3]));
    DS1302_WriteByte(DS1302_MONTH, DS1302_DecToBCD(DS1302_Time[4]));
    DS1302_WriteByte(DS1302_WEEKDAY, DS1302_DecToBCD(DS1302_Time[5]));
    DS1302_WriteByte(DS1302_YEAR, DS1302_DecToBCD(DS1302_Time[6]));
    // DS1302_WriteByte(DS1302_WP, 0x80); // Enable write protection
}

void DS1302_GetTime()
{
    DS1302_Time[0] = DS1302_ReadByte(DS1302_SECOND);
    DS1302_Time[1] = DS1302_ReadByte(DS1302_MINUTE);
    DS1302_Time[2] = DS1302_ReadByte(DS1302_HOUR);
    DS1302_Time[3] = DS1302_ReadByte(DS1302_DATE);
    DS1302_Time[4] = DS1302_ReadByte(DS1302_MONTH);
    DS1302_Time[5] = DS1302_ReadByte(DS1302_WEEKDAY);
    DS1302_Time[6] = DS1302_ReadByte(DS1302_YEAR);
}


/**
 * @brief  Convert BCD to Decimal 两位BCD码转换为十进制数
 * @param  number: BCD number
 * @retval Decimal number
 */
unsigned char DS1302_BCDToDec(unsigned char number)
{
    unsigned char result;
    result = (number / 16) * 10 + (number % 16);
    return result;
}
/**
 * @brief  Convert Decimal to BCD 十进制数转换为两位BCD码
 * @param  number: Decimal number
 * @retval BCD number
 */
unsigned char DS1302_DecToBCD(unsigned char number)
{
    unsigned char result;
    result = (number / 10) * 16 + (number % 10);
    return result;
}