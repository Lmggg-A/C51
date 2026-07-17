#include    <REGX52.H>
#include    <../include/LCD1602/LCD1602.h>
#include    <../include/Delay/Delay.h>
#include    <../include/XPT2046/XPT2046.h>

unsigned int ADC_Value;

void main()
{

    // LCD初始化
    LCD_Init();
    LCD_ShowString(1, 1, "ADJ NTC RG");
    while(1)
    {
        ADC_Value = XPT2046_ReadData(XPT2046_XP_8); // 读取X坐标的ADC值
        LCD_ShowNum(2, 1, ADC_Value, 3); // 显示ADC值的标签
        ADC_Value = XPT2046_ReadData(XPT2046_YP_8); // 读取Y坐标的ADC值
        LCD_ShowNum(2, 5, ADC_Value, 3); // 显示ADC值的标签
        ADC_Value = XPT2046_ReadData(XPT2046_VBAT_8); // 读取电池电压的ADC值
        LCD_ShowNum(2, 9, ADC_Value, 3); // 显示ADC值的标签
        func_Delay(1000); // 延时，确保显示稳定
    }
}