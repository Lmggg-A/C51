#include "key.h"
void Key_Init(void)
{
    /* 配置按键引脚为输入模式（如有必要） */
    // unsigned char key_flag = 0;
}

key_t Key_GetState(void)
{
    unsigned char key_Num = 0;
    /* 检测按键是否按下 */
    if (P3_1 == 0){
        func_Delay(20); /* 消抖延时 */
        while (P3_1 == 0);
        func_Delay(20); /* 消抖延时 */
        key_Num = KEY_BIT_1;
    }
    if (P3_0 == 0){
        func_Delay(20); /* 消抖延时 */
        while (P3_0 == 0);
        func_Delay(20); /* 消抖延时 */
        key_Num = KEY_BIT_2;
    }
    if (P3_2 == 0){
        func_Delay(20); /* 消抖延时 */
        while (P3_2 == 0);
        func_Delay(20); /* 消抖延时 */
        key_Num = KEY_BIT_3;
    }
    if (P3_3 == 0){
        func_Delay(20); /* 消抖延时 */
        while (P3_3 == 0);
        func_Delay(20); /* 消抖延时 */
        key_Num = KEY_BIT_4;
    }

    return key_Num; /* 返回按键状态 */
}