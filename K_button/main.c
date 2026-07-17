#include <regx52.h>
/**
 * @brief 延时函数，实现毫秒级延时
 * @param ms 延时时间，单位为毫秒
 * @note 该函数基于12.000MHz晶振频率设计，通过消耗CPU周期实现延时
 * @warning 延时精度受晶振频率影响，修改晶振频率需要重新调整延时参数
 */
void DelayXms(unsigned int ms)		//@12.000MHz
{
	unsigned char i, j;
    while (ms--)    //循环后--
    {
        i = 2;
        j = 239;
        do
        {
            while (--j);    //循环前--
        } while (--i);
    }
}
void main() {
    // Your C89 compliant code goes here
    unsigned char LED_Num = 0;
    P2 = ~0x01; // 初始化P2口，点亮第一个LED灯
    while (1) {
        if (P3_1 == 0)
        {
            DelayXms(20); // 消抖延时
            while (P3_1 == 0);
            DelayXms(20); // 消抖延时;
            
            LED_Num++;
            if (LED_Num > 7){
                LED_Num = 0;
            }
            
            P2 = ~(0x01<<LED_Num);
        }
        if (P3_0 == 0)
        {
            DelayXms(20); // 消抖延时
            while (P3_0 == 0);
            DelayXms(20); // 消抖延时

            if (LED_Num == 0){
                LED_Num = 7;
            }else{
                LED_Num--;
            }
            P2 = ~(0x01<<LED_Num);
        }
    }
}
