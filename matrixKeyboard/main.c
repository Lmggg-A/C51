#include <REGX52.H>
#include "include/Delay/Delay.h"
#include "include/LCD1602/LCD1602.h"
#include "include/MatrixKey/MatrixKey.h"

unsigned int True_Password = 3693;
unsigned char count = 0;

void main()
{
    unsigned int password = 0;
    unsigned char open = 0;
    LCD_Init();
    LCD_ShowString(1,1,"Plz Press Btn-16");
    LCD_ShowString(2,1,"to Open the Door");
    while(1)
    {   
        unsigned char key = MatrixKey_GetKey();

        if ((key == 16) && (open == 0))
        {
            LCD_ShowString(1,1,"Welcome! FKU!   ");
            LCD_ShowString(2,1,"                ");
            func_Delay(2000);
            open = 1;
            LCD_ShowString(1,1,"Password:       ");
        }

        if (open == 1)
        {
            if ((key != 0) && (key <= 10))
            {
                if (count < 4){
                    password *= 10;
                    password += key % 10;
                    count++;
                }
            }
            if (key == 13)
            {
                LCD_ShowString(1,1,"Reset Password: ");
                count = 0;
                True_Password = 0;
                password = 0;
                LCD_ShowNum(2,1,password,4);
                while (1)
                {
                    unsigned char key = MatrixKey_GetKey();
                    if ((key != 0) && (key <= 10))
                    {
                        if (count < 4){
                            password *= 10;
                            password += key % 10;
                            count++;
                        }
                    }
                    if (key == 14)
                    {
                        count = 0;
                        True_Password = password;
                        password = 0;
                        LCD_ShowString(1,1,"Password:       ");
                        break;
                    }
                    LCD_ShowNum(2,1,password,4);
                }
            }
            if (key == 11){
                if (password == True_Password)
                {
                    LCD_ShowString(1,12,"YES!");
                }
                else
                {
                    LCD_ShowString(1,12,"ERR!");
                }
                count = 0;
                password = 0;
            }
            if (key == 12)
            {
                count = 0;
                password = 0;
                LCD_ShowString(1,12,"    ");
            }
            if ((key == 15) && ((0 < count) && (count <= 4)))
            {
                password /= 10;
                count--;
            }
            
            // LCD_ShowNum(2,10,count,3);
            LCD_ShowNum(2,1,password,4);
        }
    }
}