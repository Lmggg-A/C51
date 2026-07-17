#include <REGX52.H>
#include "./include/Delay/Delay.h"
#include "./include/LCD1602/LCD1602.h"
#include "./include/IR/IR.h"

unsigned int Time;
unsigned char t_Address;
unsigned char t_Command;
void main()
{
    LCD_Init();
    
    IR_Init();

    while(1)
    {
        LCD_ShowNum(1, 1, IR_State, 1);
        if (IR_GetDataFlag() || IR_GetRepeatFlag())
        {
            t_Address = IR_GetAddress();
            t_Command = IR_GetCommand();
            LCD_ShowHexNum(2, 1, t_Address, 2);
            LCD_ShowHexNum(2, 5, t_Command, 2);
        }
    }
}