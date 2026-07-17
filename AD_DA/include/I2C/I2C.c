#include "I2C.h"

sbit I2C_SCL =  P2^1;
sbit I2C_SDA =  P2^0;

void I2C_Init(void)
{
    //
}

void  I2C_Start(void)
{
    I2C_SDA = 1;
    I2C_SCL = 1;
    I2C_SDA = 0;
    I2C_SCL = 0;
}

void  I2C_Stop(void)
{
    I2C_SDA = 0;
    I2C_SCL = 1;
    I2C_SDA = 1;
}

void  I2C_SendByte(unsigned char dat)
{
    unsigned char i;
    for ( i = 0; i < 8; i++)
    {
        I2C_SDA = dat & (0x80 >> i);
        I2C_SCL = 1;
        I2C_SCL = 0;
    }
}

unsigned char  I2C_RecvByte(void)
{
    unsigned char i;
    unsigned char Recvdat = 0x00;

    I2C_SDA = 1;
    for ( i = 0; i < 8; i++)
    {
        I2C_SCL = 1;
        if (I2C_SDA){
            Recvdat |= (0x80 >> i);
        }
        I2C_SCL = 0;
    }  

    return Recvdat;
}
/**
 * @brief 发送I2C应答信号
 * 
 * 该函数用于在I2C通信中发送应答(ACK)或非应答(NACK)信号
 * 通过设置SDA数据线电平，并产生SCL时钟脉冲来完成应答信号的传输
 * 
 * @param ack 应答信号值，0表示发送ACK(应答)，1表示发送NACK(非应答)
 * @return 无返回值
 */
void I2C_SendAck(unsigned char ack)
{
    I2C_SDA = ack;
    I2C_SCL = 1;
    I2C_SCL = 0;
}

unsigned char I2C_RecvAck (void)
{
    unsigned char AckBit = 0;
    I2C_SDA = 1;
    I2C_SCL = 1;
    AckBit  = I2C_SDA;
    I2C_SCL = 0;

    return AckBit;
}

