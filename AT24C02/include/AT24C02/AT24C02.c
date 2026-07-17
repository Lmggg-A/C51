#include "AT24C02.h"

#define AT24C02_ADDRESS     0xA0

void AT24C02_Init(void)
{
    I2C_Init();
}

void AT24C02_WriteByte(unsigned char address, unsigned char dat)
{
    I2C_Start();
    I2C_SendByte(AT24C02_ADDRESS);
    I2C_RecvAck();
    I2C_SendByte(address);
    I2C_RecvAck();
    I2C_SendByte(dat);
    I2C_RecvAck();
    I2C_Stop();
}

unsigned char AT24C02_ReadByte(unsigned char address)
{
    unsigned char dat;
    I2C_Start();
    I2C_SendByte(AT24C02_ADDRESS);
    I2C_RecvAck();
    I2C_SendByte(address);
    I2C_RecvAck();

    I2C_Start();
    I2C_SendByte(AT24C02_ADDRESS | 1);
    I2C_RecvAck();
    dat = I2C_RecvByte();
    I2C_SendAck(1);     // 发送NACK是I2C协议的关键部分，它告诉从机这是最后一次数据传输，从机可以根据此信号正确地结束通信过程
    I2C_Stop();
    return dat;
}

