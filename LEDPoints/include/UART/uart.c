#include "uart.h"

void UART_Init(void)    //4800bps@12.000MHz
{
	// PCON |= 0x80;		//使能波特率倍速位SMOD
	// SCON = 0x40;		//8位数据,可变波特率    打开接收  （0x40关闭接收）
	// TMOD &= 0x0F;		//清除定时器1模式位
	// TMOD |= 0x20;		//设定定时器1为8位自动重装方式
	// TL1 = 0xF3;		//设定定时初值
	// TH1 = 0xF3;		//设定定时器重装值
	// ET1 = 0;		//禁止定时器1中断
	// TR1 = 1;		//启动定时器1

    PCON &= 0x7F;		//波特率不倍速
	SCON = 0x50;		//8位数据,可变波特率
	TMOD &= 0x0F;		//清除定时器1模式位
	TMOD |= 0x20;		//设定定时器1为8位自动重装方式
	TL1 = 0xFA;		//设定定时初值
	TH1 = 0xFA;		//设定定时器重装值
	ET1 = 0;		//禁止定时器1中断
	TR1 = 1;		//启动定时器1

    EA = 1;         // Enable global interrupts
    ES = 1;         // Enable serial interrupts
}

void UART_SendByte(unsigned char byte)
{

    SBUF = byte; // Load byte into the buffer
    while (!TI); // Wait for transmission to complete
    TI = 0; // Clear the TI flag
}

unsigned char UART_RecvByte(void)
{
    while (!RI); // Wait for reception to complete
    RI = 0; // Clear the RI flag
    return SBUF; // Return the received byte
}