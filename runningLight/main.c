#include <reg52.h>
#include <stdio.h>
#include <intrins.h>

/**
 * @brief 延时函数，实现100毫秒级延时
 * @note 该函数基于12.000MHz晶振频率设计，通过消耗CPU周期实现延时
 * @warning 延时精度受晶振频率影响，修改晶振频率需要重新调整延时参数
 */
void Delay1ms()		//@12.000MHz
{
	unsigned char i, j;

	i = 2;
	j = 239;
	do
	{
		while (--j);
	} while (--i);
}
/**
 * @brief 延时函数，实现100毫秒级延时
 * @note 该函数基于12.000MHz晶振频率设计，通过消耗CPU周期实现延时
 * @warning 延时精度受晶振频率影响，修改晶振频率需要重新调整延时参数
 */
void Delay100ms()		//@12.000MHz
{
	unsigned char i, j, k;

	_nop_();
	_nop_();
	i = 5;
	j = 144;
	k = 71;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}

/**
 * @brief 延时函数，实现毫秒级延时
 * @param ms 延时时间，单位为毫秒
 * @note 该函数基于12.000MHz晶振频率设计，通过消耗CPU周期实现延时
 * @warning 延时精度受晶振频率影响，修改晶振频率需要重新调整延时参数
 */
void DelayXms(unsigned int ms)		//@12.000MHz
{
	unsigned char i, j;
    while (ms)
    {
        i = 2;
        j = 239;
        do
        {
            while (--j);
        } while (--i);
        ms--;
    }
}


void main() {
    // Your C17 compliant code goes here
    while (1) {
        // Main loop
        P2 = 0xFE; // 1111 1110
        DelayXms(100);
        P2 = 0xFD; // 1111 1101
        DelayXms(100);
        P2 = 0xFB; // 1111 1011
        DelayXms(100);
        P2 = 0xF7; // 1111 0111
        DelayXms(100);
        P2 = 0xEF; // 1110 1111
        DelayXms(100);
        P2 = 0xDF; // 1101 1111
        DelayXms(100);
        P2 = 0xBF; // 1011 1111
        DelayXms(100);
        P2 = 0x7F; // 0111 1111
        DelayXms(100);
    }
}