#include "key.h"

unsigned char key_keyNumber;

void Key_Init(void)
{
    /* 配置按键引脚为输入模式（如有必要） */
    // unsigned char key_flag = 0;
}

key_t Key_GetState(void)
{
    unsigned char key_Num = 0;
    /*   按键处理程序(定时器消抖)   */
    if (P3_1 == 0){
        key_Num = KEY_BIT_1;
    }
    if (P3_0 == 0){
        key_Num = KEY_BIT_2;
    }
    if (P3_2 == 0){
        key_Num = KEY_BIT_3;
    }
    if (P3_3 == 0){
        key_Num = KEY_BIT_4;
    }

    return key_Num; /* 返回按键状态 */

    /* 检测按键是否按下 */
    // if (P3_1 == 0){
    //     func_Delay(20); /* 消抖延时 */
    //     while (P3_1 == 0);
    //     func_Delay(20); /* 消抖延时 */
    //     key_Num = KEY_BIT_1;
    // }
    // if (P3_0 == 0){
    //     func_Delay(20); /* 消抖延时 */
    //     while (P3_0 == 0);
    //     func_Delay(20); /* 消抖延时 */
    //     key_Num = KEY_BIT_2;
    // }
    // if (P3_2 == 0){
    //     func_Delay(20); /* 消抖延时 */
    //     while (P3_2 == 0);
    //     func_Delay(20); /* 消抖延时 */
    //     key_Num = KEY_BIT_3;
    // }
    // if (P3_3 == 0){
    //     func_Delay(20); /* 消抖延时 */
    //     while (P3_3 == 0);
    //     func_Delay(20); /* 消抖延时 */
    //     key_Num = KEY_BIT_4;
    // }
    // return key_Num; /* 返回按键状态 */
}

void Key_Routine(void)
{
    static unsigned char key_NowState, key_LastState;
    key_LastState = key_NowState;
    key_NowState = Key_GetState();

    if ((key_LastState == KEY_BIT_1) && (key_NowState == 0))
    {
        key_keyNumber = 1;
    }
    if ((key_LastState == KEY_BIT_2) && (key_NowState == 0))
    {
        key_keyNumber = 2;
    }
    if ((key_LastState == KEY_BIT_3) && (key_NowState == 0))
    {
        key_keyNumber = 3;
    }
    if ((key_LastState == KEY_BIT_4) && (key_NowState == 0))
    {
        key_keyNumber = 4;
    }
    
}

key_t Key_GetNumber(void)
{
    unsigned char temp;
    temp = key_keyNumber;
    key_keyNumber = 0;
    return temp;
}