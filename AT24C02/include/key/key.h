/**
 * 文件: key.h
 * 描述: 独立按键 (C51/Keil) 头文件
 * 说明: 根据硬件修改按键端口/引脚与有效电平
 */

#ifndef __KEY_H__
#define __KEY_H__

#include <REGX52.H> /* 如非 Keil/REG52，请替换或移除 */
#include "../Delay/Delay.h"

/* 按键位掩码 (返回值使用) */
#define KEY_BIT_1  (0x01 << 0)
#define KEY_BIT_2  (0x01 << 1)
#define KEY_BIT_3  (0x01 << 2)
#define KEY_BIT_4  (0x01 << 3)

/* 按键返回值: 每位表示对应按键被按下(1)或未按下(0) */
typedef unsigned char key_t;

/* 函数原型 */
void Key_Init(void);                  /* 初始化按键IO和必要资源 */

key_t Key_GetState(void);             /* 读取稳定按键状态（按位） */

void Key_Routine(void);

key_t Key_GetNumber(void);

#endif /* __KEY_H__ */