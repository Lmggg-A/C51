#include "buzzer.h"

// 定时器初值表（对应 C4 ~ A5+，共36个半音）
unsigned int FreqTable[] = {
    0,
    63628, 63731, 63835, 63928, 64021, 64103, 64185, 64260, 64331, 64400, 64463, 64528,
    64580, 64633, 64684, 64732, 64777, 64820, 64860, 64898, 64934, 64968, 65000, 65030, 
    65058, 65085, 65110, 65134, 65157, 65178, 65198, 65217, 65235, 65252, 65268, 65283 
};

// 回春丹《鲜花》副歌主旋律（最具辨识度部分）
unsigned char Music_0[] =  {
    // "Twinkle twinkle little star"
    13, 4,   // C5
    13, 4,   // C5
    20, 4,   // G5
    20, 4,   // G5
    
    22, 4,   // A5
    22, 4,   // A5
    20, 8,   // G5 (2拍)

    // "How I wonder what you are"
    19, 4,   // F5
    19, 4,   // F5
    17, 4,   // E5
    17, 4,   // E5

    15, 4,   // D5
    15, 4,   // D5
    13, 8,   // C5 (2拍)

    0, 0     // 结束
};

unsigned char FreqSelect = 0;
unsigned char MusicSelect = 0;

void Buzzer_Delay500us()		// 500us@11.0592MHz
{
	unsigned char i;
	i = 227;
	while (--i);
}

void Buzzer_Init(void)
{
    BUZZER = 0;
}

void Buzzer_tip(unsigned int ms)
{
    unsigned int i;
    for ( i = 0; i < ms*2; i++)
    {
        BUZZER = !BUZZER;
        Buzzer_Delay500us();
    }
}

// 播放音乐（需在定时器0中断中调用，或主循环轮询）
void Buzzer_Play(void)
{
    if (Music_0[MusicSelect] != 0)
    {
        FreqSelect = Music_0[MusicSelect];      // 取音符索引
        MusicSelect++;                          // 指向下一项（节拍）
        func_Delay(117 * Music_0[MusicSelect]); // 节拍延时（≈128BPM）
        MusicSelect++;                          // 指向下一个音符
        
        TR0 = 0;        // 关闭定时器（防止干扰）
        func_Delay(5);  // 短暂消音间隙
        TR0 = 1;        // 重新开启（由外部设置TH0/TL0）
    }
    else
    {
        TR0 = 0;        // 播放结束，关闭蜂鸣
        BUZZER = 0;
    }
}