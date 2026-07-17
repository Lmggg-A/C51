#ifndef _I2C_H_
#define _I2C_H_

#include <REGX52.H>

void I2C_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_SendByte(unsigned char dat);
unsigned char I2C_RecvByte(void);
unsigned char I2C_RecvAck(void);
void I2C_SendAck(unsigned char ack);


#endif