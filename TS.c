#include <REGX52.H>
#include "ADC.h"
#include "Delay.h"

// TS300B浑浊度传感器校准参数
// TS300B输出：0~5V对应浑浊度 0~1000 NTU
// ADC0832：0~255对应 0~5V

// 标准值校准（使用标准浊度液标定）
unsigned char Turbidity_Clear_ADC = 220;    // 清水对应的ADC值（出厂约220）(需进行校准)
unsigned char Turbidity_Dirty_ADC = 10;     // 浑浊水对应的ADC值（出厂约10）

/**
  * @brief  浑浊度传感器初始化
  * @param  无
  * @retval 无
  */
void Turbidity_Sensor_Init(void)
{
	ADC0832_Init();
	Delay(100);
}

/**
  * @brief  读取原始ADC值(多次采样平均)
  * @brief  从CH0通道读取浑浊度传感器数据
  * @param  无
  * @retval ADC值(0-255)
  */
unsigned char Turbidity_GetADC(void)
{
	// 读取8次求平均(去除随机噪声)
	return ADC0832_ReadAverage(8);
}

/**
  * @brief  根据ADC值计算浑浊度(NTU)
  * @brief  TS300B输出: 清水(高电压)→ 浑浊水(低电压)
  * @brief  浑浊度与ADC值成反向关系：ADC值越低，浑浊度越高
  * @param  ADC_Value ADC原始值(0-255)
  * @retval 浑浊度值(单位：NTU, 范围：0-1000)
  */
unsigned int Turbidity_GetValue(unsigned char ADC_Value)
{
	unsigned int Turbidity_NTU;
	
	// 使用线性映射方法：
	// 清水(ADC=220) → NTU=0
	// 浑浊水(ADC=10) → NTU=1000
	// 
	// 公式: NTU = (Turbidity_Clear_ADC - ADC_Value) / (Turbidity_Clear_ADC - Turbidity_Dirty_ADC) * 1000
	
	if(ADC_Value >= Turbidity_Clear_ADC)
	{
		// ADC值大于清水值，表示液体非常清澈
		Turbidity_NTU = 0;
	}
	else if(ADC_Value <= Turbidity_Dirty_ADC)
	{
		// ADC值小于浑浊水值，表示液体非常浑浊
		Turbidity_NTU = 1000;
	}
	else
	{
		// 中间值，进行线性插值计算
		Turbidity_NTU = (Turbidity_Clear_ADC - ADC_Value) * 1000 / 
		                (Turbidity_Clear_ADC - Turbidity_Dirty_ADC);
	}
	
	return Turbidity_NTU;
}

/**
  * @brief  获取校准后的浑浊度值(NTU)
  * @param  无
  * @retval 浑浊度值(单位：NTU, 范围：0-1000)
  */
unsigned int Turbidity_GetTurbidity(void)
{
	unsigned char ADC_Value;
	
	ADC_Value = Turbidity_GetADC();
	
	return Turbidity_GetValue(ADC_Value);
}

/**
  * @brief  获取原始ADC值（用于调试校准）
  * @param  无
  * @retval ADC原始值(0-255)
  */
unsigned char Turbidity_GetADC_Raw(void)
{
	return ADC0832_Read();
}

/**
  * @brief  浑浊度传感器校准函数
  * @brief  使用两个标准液进行校准
  * @param  Clear_ADC 清水对应的ADC值
  * @param  Dirty_ADC 浑浊水对应的ADC值
  * @retval 无
  */
void Turbidity_Calibration(unsigned char Clear_ADC, unsigned char Dirty_ADC)
{
	Turbidity_Clear_ADC = Clear_ADC;
	Turbidity_Dirty_ADC = Dirty_ADC;
}

/**
  * @brief  获取液体清洁度等级（文字描述）
  * @param  Turbidity_NTU 浑浊度值(NTU)
  * @retval 清洁度等级字符串
  */
char* Turbidity_GetLevel(unsigned int Turbidity_NTU)
{
	if(Turbidity_NTU < 50)
	{
		return "VClear";  // 非常清澈 (Very Clear)
	}
	else if(Turbidity_NTU < 150)
	{
		return "Clear ";  // 清澈 (Clear)
	}
	else if(Turbidity_NTU < 300)
	{
		return "Fair  ";  // 一般 (Fair)
	}
	else if(Turbidity_NTU < 600)
	{
		return "Turbid";  // 浑浊 (Turbid)
	}
	else
	{
		return "VTurbd";  // 非常浑浊 (Very Turbid)
	}
}