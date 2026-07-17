#include "Delay.h"

void func_Delay(unsigned int t)
{
    unsigned char i, j;
	while (t--)
	{
		i = 2;
		j = 199;
		do
		{
			while (--j);
		} while (--i);
	}    
}