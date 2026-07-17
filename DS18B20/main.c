#include  <REGX52.H>
#include "./include/DS18B20/DS18B20.h"
#include "./include/LCD1602/LCD1602.h"
#include "./include/Delay/Delay.h"
#include "./include/key/key.h"
#include "./include/AT24C02/AT24C02.h"
#include "include/timer/timer.h"

float T,TShow;
char TLow, THigh;
unsigned char key_number;
void main()
{
  DS18B20_ConvertT();
  func_Delay(1000);
  // 读取存储的温度阈值
  THigh = AT24C02_ReadByte(0x00);
  TLow = AT24C02_ReadByte(0x01);
  // 初始值合理性检查
  if (THigh < TLow || THigh > 125 || TLow < -55)
  {
    THigh = 25;
    TLow = 15;
  }
  Timer0_init();
  LCD_Init();
  LCD_ShowString(1,1,"T:");
  LCD_ShowString(2,1,"TH:");
  LCD_ShowString(2,9,"TL:");
  // 温度阈值显示
  LCD_ShowSignedNum(2,4,THigh,3);
  LCD_ShowSignedNum(2,12,TLow,3);
  while(1)
  {
    // 温度读取及显示
    DS18B20_ConvertT();
    T=DS18B20_ReadT();
    if (T < 0)
    {
      LCD_ShowChar(1,3,'-');
      TShow = -T;
    }
    else
    {
      LCD_ShowChar(1,3,'+');
      TShow = T;
    }
    LCD_ShowNum(1,4,TShow,3);
    LCD_ShowChar(1,7,'.');
    LCD_ShowNum(1,8,(unsigned long)(TShow*10000)%10000,2);

    // 按键读取
    key_number = Key_GetState();
    if (key_number)
    {
      if (key_number == KEY_BIT_1)
      {
        THigh++;
        if (THigh > 125)
        {
            THigh = 125;
        }
      }
      if (key_number == KEY_BIT_2)
      {
        THigh--;
        if (THigh <= TLow)
        {
            THigh++;
        }
      }
      if (key_number == KEY_BIT_3)
      {
        TLow++;
        if (TLow >= THigh)
        {
            TLow--;
        }
      }
      if (key_number == KEY_BIT_4)
      {
        TLow--;
        if (TLow < -55)
        {
            TLow = -55;
        }
      }

      // 存储当前设定值
      AT24C02_WriteByte(0x00,THigh);
      func_Delay(5);
      AT24C02_WriteByte(0x01,TLow);
      func_Delay(5);
    }

    // 温度阈值判断及更新显示
    LCD_ShowSignedNum(2,4,THigh,3);
    LCD_ShowSignedNum(2,12,TLow,3);
    if (T > THigh)
    {
      LCD_ShowString(1,13,"OV:H");
    }
    else if (T < TLow)
    {
      LCD_ShowString(1,13,"OV:L");
    }
    else
    {
      LCD_ShowString(1,13,"    ");
    }
    
  }
}