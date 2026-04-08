#ifndef __UT_H__
#define __UT_H__
#include <REGX52.H>

sbit Trig = P1^6; // 定义触发引脚 [ref_1]
sbit Echo = P1^5; // 定义回响引脚 [ref_1]

extern unsigned long pulse_width_us ;
void Timer0_Init(void);
void UT_Init(void);
void UT_Trig(void);
unsigned int Measure(void);

#endif