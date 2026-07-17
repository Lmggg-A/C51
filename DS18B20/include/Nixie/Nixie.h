#ifndef __NIXIE_H__
#define __NIXIE_H__

#include <REGX52.H>

void Nixie_Init(void);
void Nixie_SetBuf(unsigned char pos, unsigned char num);
void Nixie_Display(unsigned char pos, unsigned char num);
void Nixie_Routine(void);

extern unsigned char last_Number;

#endif