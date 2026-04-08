#include <REGX52.H>
#include "Delay.h"
#include <intrins.h>
sbit Trig = P1^6; // 定义触发引脚 [ref_1]
sbit Echo = P1^5; // 定义回响引脚 [ref_1]
unsigned long pulse_width_us = 0; // 用于存储高电平时间
/**
  * @brief  初始化定时器0，用于精确计时
  * @param  无
  * @retval 无
  * @ref    [ref_1] 利用定时器计算回响信号时间
  */
void Timer0_Init() {
    TMOD &= 0xF0; // 清除T0模式位
    TMOD |= 0x01; // 设置T0为模式1，16位定时器 [ref_1]
    TH0 = 0;      // 初值清零
    TL0 = 0;
    ET0 = 0;      // 本例使用查询方式，可关闭中断
}
/**
  * @brief  初始化超声波模块引脚
  * @param  无
  * @retval 无
  */
void UT_Init() {
    Trig = 0;
    Echo = 0; // 确保Echo引脚为输入状态，具体取决于单片机IO模式
    Timer0_Init();
}
/**
  * @brief  发送触发脉冲
  * @param  无
  * @retval 无
  * @ref    [ref_1] 需要至少10us的高电平
  */
void UT_Trig() {
    Trig = 1;
    Delay (20); // 延时约20us，满足触发要求 [ref_1]
    Trig = 0;
}
/**
  * @brief  测量距离
  * @param  无
  * @retval 返回测量的距离值（单位：厘米）
  * @ref    [ref_1] 测量回响信号高电平时间并计算距离
  */
unsigned int Measure() {
    unsigned int dist_cm;
    
    UT_Trig(); // 触发测量
    // 等待Echo引脚变高（回波开始）
    while(Echo == 0);
    TR0 = 1; // 启动定时器0 [ref_1]
    // 等待Echo引脚变低（回波结束）
    while(Echo == 1);
    TR0 = 0; // 停止定时器0 [ref_1]
    // 计算高电平时间（单位：微秒），假设定时器每计数一次为1us (12MHz晶振)
    pulse_width_us = (TH0 << 8) | TL0; // 合并定时器高低字节 [ref_1]
    
    // 计算距离：距离(cm) = (时间(us) * 34000(cm/s)) / 2 / 10^6(us/s) ≈ 时间 * 0.017
    dist_cm = (unsigned int)(pulse_width_us * 0.017f); // [ref_1]
    // 复位定时器为下一次测量做准备
    TH0 = 0;
    TL0 = 0;
    return dist_cm;
}
