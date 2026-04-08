#include <REGX52.H>
#include "Delay.h"

// ADC0832引脚定义
sbit ADC_CS = P1^5;    // 片选信号
sbit ADC_CLK = P1^1;   // 时钟信号
sbit ADC_DI = P1^2;    // 数据输入
sbit ADC_DO = P1^3;    // 数据输出

/**
  * @brief  ADC0832初始化
  * @param  无
  * @retval 无
  */
void ADC0832_Init(void)
{
	ADC_CS = 1;
	ADC_CLK = 1;
	ADC_DI = 1;
}

/**
  * @brief  ADC0832延时函数
  * @param  无
  * @retval 无
  */
void ADC0832_Delay(void)
{
	unsigned char i;
	for(i = 0; i < 5; i++);
}

/**
  * @brief  ADC0832读取单个通道值
  * @brief  通道选择: CH0或CH1
  * @param  Channel 通道号(0或1)
  * @retval 转换后的8位数字值(0-255)
  */
unsigned char ADC0832_ReadChannel(unsigned char Channel)
{
	unsigned char i;
	unsigned char ADC_Data = 0;
	
	// 片选拉低，开始转换
	ADC_CS = 0;
	ADC0832_Delay();
	
	// 发送控制字节
	// 控制字格式: 10SMMM00
	// S: 起始位(1)
	// M: 通道选择(000为CH0, 010为CH1)
	if(Channel == 0)
	{
		ADC_DI = 1;  // 第1位: 1
		ADC_CLK = 0;
		ADC0832_Delay();
		ADC_CLK = 1;  // 上升沿
		ADC0832_Delay();
		
		ADC_DI = 0;  // 第2位: 0
		ADC_CLK = 0;
		ADC0832_Delay();
		ADC_CLK = 1;
		ADC0832_Delay();
		
		ADC_DI = 0;  // 第3位: 0
		ADC_CLK = 0;
		ADC0832_Delay();
		ADC_CLK = 1;
		ADC0832_Delay();
		
		ADC_DI = 0;  // 第4位: 0
		ADC_CLK = 0;
		ADC0832_Delay();
		ADC_CLK = 1;
		ADC0832_Delay();
	}
	else if(Channel == 1)
	{
		ADC_DI = 1;  // 第1位: 1
		ADC_CLK = 0;
		ADC0832_Delay();
		ADC_CLK = 1;
		ADC0832_Delay();
		
		ADC_DI = 0;  // 第2位: 0
		ADC_CLK = 0;
		ADC0832_Delay();
		ADC_CLK = 1;
		ADC0832_Delay();
		
		ADC_DI = 1;  // 第3位: 1 ← CH1的区别在这里
		ADC_CLK = 0;
		ADC0832_Delay();
		ADC_CLK = 1;
		ADC0832_Delay();
		
		ADC_DI = 0;  // 第4位: 0
		ADC_CLK = 0;
		ADC0832_Delay();
		ADC_CLK = 1;
		ADC0832_Delay();
	}
	
	// 读取8位数据
	for(i = 0; i < 8; i++)
	{
		ADC_CLK = 0;
		ADC0832_Delay();
		ADC_CLK = 1;
		ADC0832_Delay();
		
		ADC_Data <<= 1;  // 左移一位
		ADC_Data |= ADC_DO;  // 读取DO引脚
	}
	
	// 片选拉高，结束转换
	ADC_CS = 1;
	ADC0832_Delay();
	
	return ADC_Data;
}

/**
  * @brief  ADC0832读取模拟值(CH0通道)
  * @param  无
  * @retval ADC转换后的数字值(0-255)
  */
unsigned char ADC0832_Read(void)
{
	return ADC0832_ReadChannel(0);  // 使用CH0通道
}

/**
  * @brief  ADC0832读取模拟值(CH1通道)
  * @param  无
  * @retval ADC转换后的数字值(0-255)
  */
unsigned char ADC0832_Read_CH1(void)
{
	return ADC0832_ReadChannel(1);  // 使用CH1通道
}

/**
  * @brief  ADC0832读取多次求平均值(去噪) - CH0通道
  * @param  Count 读取次数
  * @retval 平均后的ADC值
  */
unsigned char ADC0832_ReadAverage(unsigned char Count)
{
	unsigned char i;
	unsigned int Sum = 0;
	
	for(i = 0; i < Count; i++)
	{
		Sum += ADC0832_Read();
		Delay(10);  // 每次读取间隔10ms
	}
	
	return (unsigned char)(Sum / Count);  // 返回平均值
}

/**
  * @brief  ADC0832读取多次求平均值(去噪) - CH1通道
  * @param  Count 读取次数
  * @retval 平均后的ADC值
  */
unsigned char ADC0832_ReadAverage_CH1(unsigned char Count)
{
	unsigned char i;
	unsigned int Sum = 0;
	
	for(i = 0; i < Count; i++)
	{
		Sum += ADC0832_Read_CH1();  // 读取CH1通道
		Delay(10);  // 每次读取间隔10ms
	}
	
	return (unsigned char)(Sum / Count);  // 返回平均值
}