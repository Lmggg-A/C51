#include "IR.h"

unsigned int IR_Time;
unsigned char IR_State;

unsigned char IR_Code[4];
unsigned char IR_Code_Index;

unsigned char IR_RepeatFlag;
unsigned char IR_DataFlag;
unsigned char IR_Address;
unsigned char IR_Command;

void IR_Init(void)
{
	IR_Time = 0;
	IR_State = 0;
	IR_Code_Index = 0;
	IR_RepeatFlag = 0;
	IR_DataFlag = 0;
	IR_Address = 0;
	IR_Command = 0;
	IR_Code[0] = IR_Code[1] = IR_Code[2] = IR_Code[3] = 0;

	Timer0_init(); /* 初始化定时器0 */
	Int0_init(); /* 初始化外部中断0 */
}

unsigned char IR_GetDataFlag(void)
{
	if (IR_DataFlag)
	{
		IR_DataFlag = 0; /* 清除数据接收完成标志 */
		return 1; /* 返回数据接收完成标志 */
	}
	
	return 0; /* 返回数据接收完成标志 */
}

unsigned char IR_GetRepeatFlag(void)
{
	if (IR_RepeatFlag)
	{
		IR_RepeatFlag = 0; /* 清除数据接收完成标志 */
		return 1; /* 返回数据接收完成标志 */
	}
	
	return 0; /* 返回数据接收完成标志 */
}

unsigned char IR_GetAddress(void)
{
	return IR_Address; /* 返回地址码 */
}
unsigned char IR_GetCommand(void)
{
	return IR_Command; /* 返回命令码 */
}


void Int0_Routine() interrupt 0
{
	if (IR_State == 0)
	{
		Timer0_setCounter(0); /* 重置定时器计数 */
		Timer0_run(1); /* 启动定时器0 */
		IR_State = 1; /* 进入接收状态 */
	}
	else if (IR_State == 1)
	{
		IR_Time = Timer0_getCounter(); /* 获取当前定时器计数值 */
		Timer0_setCounter(0); /* 重置定时器计数 */
	
		if ((IR_Time > 12000) && (IR_Time < 14000))
		{
			IR_State = 2; /* 进入数据接收状态 */
			IR_Code_Index = 0;
			IR_Code[0] = IR_Code[1] = IR_Code[2] = IR_Code[3] = 0;
		}
		else if ((IR_Time > 9800) && (IR_Time < 11600))
		{
			IR_RepeatFlag = 1; /* 设置重复码标志 */
			Timer0_run(0); /* 停止定时器0 */
			IR_State = 0;
		}
		else
		{
			IR_State = 1; /* 重新等待起始信号 */
		}
	}
	else if (IR_State == 2)
	{
		IR_Time = Timer0_getCounter(); /* 获取当前定时器计数值 */
		Timer0_setCounter(0); /* 重置定时器计数 */
	
		if ((IR_Time > 900) && (IR_Time < 1400))
		{
			IR_Code[IR_Code_Index/8] &= ~(1 << (IR_Code_Index % 8)); /* 接收数据位0 */
			IR_Code_Index++; /* 数据位索引递增 */
		}
		else if ((IR_Time > 1850) && (IR_Time < 2450))
		{
			IR_Code[IR_Code_Index/8] |= (1 << (IR_Code_Index % 8)); /* 接收数据位1 */
			IR_Code_Index++; /* 数据位索引递增 */
		}
		else
		{
			IR_Code_Index = 0; /* 数据位索引重置 */
			IR_State = 1; /* 重新等待起始信号 */
		}

		if (IR_Code_Index >= 32)
		{
			IR_Code_Index = 0; /* 数据位索引重置 */
			if ((IR_Code[0] == (unsigned char)~IR_Code[1]) && (IR_Code[2] == (unsigned char)~IR_Code[3]))
			{
				P2 = 0; /* 接收完成，执行相应操作 */
				IR_Address = IR_Code[0]; /* 获取地址码 */
				IR_Command = IR_Code[2]; /* 获取命令码 */
				IR_DataFlag = 1; /* 设置数据接收完成标志 */
			}
			Timer0_run(0); /* 停止定时器0 */
			IR_State = 0;
		}
	}
}
