#include <REGX52.H>
#include "include/Delay/Delay.h"
#include "include/Nixie/Nixie.h"
#include "include/Key/Key.h"
#include "include/timer/timer.h"
#include "include/Buzzer/buzzer.h"


void main(void)
{
    Timer0_init();
	// Nixie_Init();
	while(1)
	{
        // 检测按键触发蜂鸣器
        // keyNum = Key_GetState();
        // if (keyNum)
        // {
        //     Buzzer_tip(100);
        //     Nixie_Display(0, keyNum);
        // }

        // 蜂鸣器播放音乐
        Buzzer_Play();

	}
}