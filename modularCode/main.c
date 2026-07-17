#include <REGX52.H>
#include "include\digital\Digital.h"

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



