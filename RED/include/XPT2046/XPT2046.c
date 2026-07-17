#include "XPT2046.h"
#include "./include/Delay/Delay.h"

sbit XPT2046_CS = P3^5;     // 片选信号
sbit XPT2046_CLK = P3^6;    // 时钟信号
sbit XPT2046_DIN = P3^4;    // 数据输入信号
sbit XPT2046_DOUT = P3^7;   // 数据输出信号

unsigned int XPT2046_ReadData(unsigned char command)
{
    unsigned int temp = 0;
    unsigned char i;

    XPT2046_CS = 0; // 片选信号拉低，开始通信
    XPT2046_CLK = 0; // 时钟信号拉低

    // 发送命令
    for (i = 0; i < 8; i++)
    {
        XPT2046_DIN = command & (0x80 >> i); // 发送最高位
        XPT2046_CLK = 1; // 时钟信号拉高，完成一次数据传输
        XPT2046_CLK = 0; // 时钟信号拉低
    }

    // 接收数据
    for (i = 0; i < 16; i++)
    {
        XPT2046_CLK = 1; // 时钟信号拉高
        XPT2046_CLK = 0; // 时钟信号拉低
        if (XPT2046_DOUT)
        {
            temp |= (0x8000 >> i); // 如果数据输出信号为高电平，设置对应位
        }
        func_Delay(1); // 短暂延时，确保数据稳定
        
    }

    XPT2046_CS = 1; // 片选信号拉高，结束通信

    if (command & 0x08)
    {
        temp >>= 8; // 如果是8位模式，右移3位，保留高8位
        
    }
    else
    {
        temp >>= 4; // 如果是12位模式，右移4位，保留高12位
    }
    
    return temp;
}