#include <REGX52.H>

void func_DigitalNumberShow(unsigned char pos, unsigned char num);
void func_Delay(unsigned int t);
unsigned char arr_Digital[] = {0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f};

void main()
{
    unsigned char count = 1;
    while(1)
    {        
        func_DigitalNumberShow(count,count);
        count++;
        if (count>=9){
            count = 1;
        }
    }
}

void func_DigitalNumberShow(unsigned char pos, unsigned char num)
{
    switch (pos)
    {
        case 1:
            P2_4 = 0;
            P2_3 = 0;
            P2_2 = 0;
            break;
        case 2:
            P2_4 = 0;
            P2_3 = 0;
            P2_2 = 1;
            break;
        case 3:
            P2_4 = 0;
            P2_3 = 1;
            P2_2 = 0;
            break;
        case 4:
            P2_4 = 0;
            P2_3 = 1;
            P2_2 = 1;
            break;
        case 5:
            P2_4 = 1;
            P2_3 = 0;
            P2_2 = 0;
            break;
        case 6:
            P2_4 = 1;
            P2_3 = 0;
            P2_2 = 1;
            break;
        case 7:
            P2_4 = 1;
            P2_3 = 1;
            P2_2 = 0;
            break;
        case 8:
            P2_4 = 1;
            P2_3 = 1;
            P2_2 = 1;
            break;
        default:
            break;
    
    }
    P0 = arr_Digital[num];
    func_Delay(1);      // 保证数码管稳定显示
    P0 = 0x00;        // 关闭数码管，防止重影
}

void func_Delay(unsigned int t)
{
    unsigned char i, j;
    while (t--)    //循环后--
    {
        i = 2;
        j = 239;
        do
        {
            while (--j);    //循环前--
        } while (--i);
    }
}