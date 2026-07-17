#ifndef __UART_H__
#define __UART_H__

#include <REGX52.H>

void UART_Init(void);
void UART_SendByte(unsigned char byte);
unsigned char UART_RecvByte(void);

void UART_Routine(void);

#endif