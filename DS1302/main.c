#include <REGX52.H>
#include "include/DS1302/DS1032.h"
#include "include/LCD1602/LCD1602.h"
#include "include/Delay/Delay.h"
#include "include/key/key.h"
#include "include/timer/timer.h"

unsigned char key_state;
unsigned char key1_flag = 0, key2_cnt = 0, key3_flag = 0, key4_flag = 0;
unsigned char code month_days[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
unsigned char leapYear = 0;
unsigned char curMonthMAXDays = 31;

void main()
{

	LCD_Init();
    Key_Init();
    Timer0_init();
    DS1302_Init();

    LCD_ShowString(1,1,"  -  -  -  ");
    LCD_ShowString(2,1,"  :  :  ");
    DS1302_SetTime();
	while(1)
	{
        // DSP时钟常态显示
        if (!key1_flag)
        {
            DS1302_GetTime();
            LCD_ShowNum(1,1,DS1302_Time[6],2);
            LCD_ShowNum(1,4,DS1302_Time[4],2);
            LCD_ShowNum(1,7,DS1302_Time[3],2);
            LCD_ShowNum(1,10,DS1302_Time[5],2);
            LCD_ShowNum(2,1,DS1302_Time[2],2);
            LCD_ShowNum(2,4,DS1302_Time[1],2);
            LCD_ShowNum(2,7,DS1302_Time[0],2);
        }
        // DSP修改状态时钟显示
        else
        {
            // 选中状态显示
            if (Timer_flag)
            {
                if (key2_cnt < 4)
                    LCD_ShowString(1,1+key2_cnt*3,"  ");
                else
                    LCD_ShowString(2,1+(key2_cnt-4)*3,"  ");
            }
            else
            {
                LCD_ShowNum(1,1,DS1302_Time[6],2);
                LCD_ShowNum(1,4,DS1302_Time[4],2);
                LCD_ShowNum(1,7,DS1302_Time[3],2);
                LCD_ShowNum(1,10,DS1302_Time[5],2);
                LCD_ShowNum(2,1,DS1302_Time[2],2);
                LCD_ShowNum(2,4,DS1302_Time[1],2);
                LCD_ShowNum(2,7,DS1302_Time[0],2);
            }

            // 修改选中项
            switch (key2_cnt)
            {
            // 年
            case 0:
                // 选中项+1
                if (key3_flag)
                {
                    key3_flag = 0;
                    DS1302_Time[6] += 1;
                    if ( DS1302_Time[6] > 99 )
                        DS1302_Time[6] = 0;
                }
                // 选中项-1
                if (key4_flag)
                {
                    key4_flag = 0;
                    if (DS1302_Time[6] == 0)
                        DS1302_Time[6] = 99;
                    else
                        DS1302_Time[6] -= 1;
                }
                // 确定平年or闰年
                if (DS1302_Time[6] % 4 == 0)
                    leapYear = 1;
                else
                    leapYear = 0;
                // 判断所选月份天数
                if ((leapYear == 1) && (DS1302_Time[4] == 2))
                    curMonthMAXDays = month_days[DS1302_Time[4] - 1] + 1;
                else
                    curMonthMAXDays = month_days[DS1302_Time[4] - 1];

                // 判断月份天数是否溢出，如果溢出则改为当前月份最大值
                if (DS1302_Time[3] > curMonthMAXDays)
                    DS1302_Time[3] = curMonthMAXDays;

                break;
            // 月
            case 1:
                // 选中项+1
                if (key3_flag)
                {
                    key3_flag = 0;
                    DS1302_Time[4] += 1;
                    if ( DS1302_Time[4] > 12 )
                        DS1302_Time[4] = 1;
                }
                // 选中项-1
                if (key4_flag)
                {
                    key4_flag = 0;
                    if (DS1302_Time[4] == 1)
                        DS1302_Time[4] = 12;
                    else
                        DS1302_Time[4] -= 1;
                }

                // 判断所选月份天数
                if ((leapYear == 1) && (DS1302_Time[4] == 2))
                    curMonthMAXDays = month_days[DS1302_Time[4] - 1] + 1;
                else
                    curMonthMAXDays = month_days[DS1302_Time[4] - 1];
                // 判断月份天数是否溢出，如果溢出则改为当前月份最大值
                if (DS1302_Time[3] > curMonthMAXDays)
                    DS1302_Time[3] = curMonthMAXDays;

                break;
            // 日
            case 2:
                // 选中项+1
                if (key3_flag)
                {
                    key3_flag = 0;
                    DS1302_Time[3] += 1;
                    if ( DS1302_Time[3] > curMonthMAXDays )
                        DS1302_Time[3] = 1;
                }
                // 选中项-1
                if (key4_flag)
                {
                    key4_flag = 0;
                    if ( DS1302_Time[3] == 1 )
                        DS1302_Time[3] = curMonthMAXDays;
                    else
                        DS1302_Time[3]--;
                }                
                break;
            // 星期
            case 3:
                // 选中项+1
                if (key3_flag)
                {
                    key3_flag = 0;
                    DS1302_Time[5] += 1;
                    if ( DS1302_Time[5] > 7 )
                        DS1302_Time[5] = 1;
                }
                // 选中项-1
                if (key4_flag)
                {
                    key4_flag = 0;
                    if (DS1302_Time[5] == 1)
                        DS1302_Time[5] = 7;
                    else
                        DS1302_Time[5] -= 1;
                }                
                break;
            // 时
            case 4:
                // 选中项+1
                if (key3_flag)
                {
                    key3_flag = 0;
                    DS1302_Time[2] += 1;
                    if ( DS1302_Time[2] > 23 )
                        DS1302_Time[2] = 0;
                }
                // 选中项-1
                if (key4_flag)
                {
                    key4_flag = 0;
                    if (DS1302_Time[2] == 0)
                        DS1302_Time[2] = 23;
                    else
                        DS1302_Time[2] -= 1;
                }                
                break;
            // 分
            case 5:
                // 选中项+1
                if (key3_flag)
                {
                    key3_flag = 0;
                    DS1302_Time[1] += 1;
                    if ( DS1302_Time[1] > 59 )
                        DS1302_Time[1] = 0;
                }
                // 选中项-1
                if (key4_flag)
                {
                    key4_flag = 0;
                    if (DS1302_Time[1] == 0)
                        DS1302_Time[1] = 59;
                    else
                        DS1302_Time[1] -= 1;
                }                
                break;
            // 秒
            case 6:
                // 选中项+1
                if (key3_flag)
                {
                    key3_flag = 0;
                    DS1302_Time[0] += 1;
                    if ( DS1302_Time[0] > 59 )
                        DS1302_Time[0] = 0;
                }
                // 选中项-1
                if (key4_flag)
                {
                    key4_flag = 0;
                    if (DS1302_Time[0] == 0)
                        DS1302_Time[0] = 59;
                    else
                        DS1302_Time[0] -= 1;
                }                
                break;
            default:
                break;
            }
        }
        
        // 按键处理
        key_state = Key_GetState();
        switch (key_state)
        {
        case KEY_BIT_1:
            // 修改/确认键
            if (key1_flag)          // 1为修改状态 0为确认状态
            {
                key1_flag = 0;

                // 修正设定天数与月份是否相符——————平年or闰年
                if (leapYear && (DS1302_Time[4] == 2))
                {
                    if ( DS1302_Time[3] > (month_days[DS1302_Time[4]-1]+1) )
                        DS1302_Time[3] = (month_days[DS1302_Time[4]-1]+1);
                }
                else
                {
                    if ( DS1302_Time[3] > month_days[DS1302_Time[4]-1] )
                        DS1302_Time[3] = month_days[DS1302_Time[4]-1];
                }

                DS1302_SetTime();
            }
            else
            {
                key1_flag = 1;
            }
            
            break;
        case KEY_BIT_2:
            // 下一项
            key2_cnt++;
            if (key2_cnt>=7)
            {
                key2_cnt = 0;
            }
            
            break;
        case KEY_BIT_3:
            // 当前选中项+1, 注意溢出
            if (key1_flag)
            {
                key3_flag = 1;
            }
            break;
        case KEY_BIT_4:
            // 当前选中项-1, 注意溢出
            if (key1_flag)
            {
                key4_flag = 1;
            }
            break;
        default:
            break;
        }
	}
}
