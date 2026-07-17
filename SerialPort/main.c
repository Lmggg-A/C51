#include <REGX52.H>
#include "include/UART/uart.h"
#include "include/Delay/delay.h"

unsigned char receivedByte = 0;
unsigned char receivedFlag = 0;

void main()
{
    unsigned char number = 0;
    UART_Init();
    
	while(1)
	{
		// UART_SendByte(number++);
        // func_Delay(1000);
        // number = UART_RecvByte();
        // P2 = ~number;
        if (receivedFlag == 1)
        {
            UART_SendByte(receivedByte);
            receivedFlag = 0;
        }
	}
}


void UART_Routine(void) interrupt 4
{
    if (RI)
    {
        receivedByte = UART_RecvByte();
        receivedFlag = 1;
        P2 = ~receivedByte;
    }
    
}