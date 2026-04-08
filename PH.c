#include <REGX52.H>
#include "ADC.h"
#include "Delay.h"

// PH传感器校准参数
unsigned char pH4_ADC_Value = 59;    // pH4.0对应的ADC值(出厂默认)（需进行校准？）
unsigned char pH7_ADC_Value = 127;   // pH7.0对应的ADC值(出厂默认)

/**
  * @brief  PH传感器初始化
  * @param  无
  * @retval 无
  */
void PH_Sensor_Init(void)
{
	ADC0832_Init();
	Delay(100);
}

/**
  * @brief  读取原始ADC值(多次采样平均)
  * @brief  从CH1通道读取PH传感器数据
  * @param  无
  * @retval ADC值(0-255)
  */
unsigned char PH_GetADC(void)
{
	// 读取8次求平均(去除随机噪声)
	// 从CH1通道读取
	return ADC0832_ReadAverage_CH1(8);
}

/**
  * @brief  根据ADC值计算PH值
  * @brief  PH-4502C输出: 0V->pH0, 3.3V->pH14
  * @brief  ADC: 0->0V, 255->5V (参考电压5V)
  * @brief  计算公式: PH = 14 * (ADC / 255) * (3.3 / 5)
  * @param  ADC_Value ADC原始值(0-255)
  * @retval PH值(已乘以10，如70表示7.0)
  */
int PH_GetValue(unsigned char ADC_Value)
{
	int pH_Value;
	
	// 使用两点校准法
	// pH = 7.0 + (ADC_Value - pH7_ADC_Value) / (pH4_ADC_Value - pH7_ADC_Value) * (4.0 - 7.0)
	// 即: pH = 7.0 - (ADC_Value - pH7_ADC_Value) / (pH7_ADC_Value - pH4_ADC_Value) * 3.0
	
	if(ADC_Value > pH7_ADC_Value)
	{
		// ADC值大于pH7.0对应值，则PH < 7.0
		pH_Value = 70 - ((ADC_Value - pH7_ADC_Value) * 30) / (pH7_ADC_Value - pH4_ADC_Value);
	}
	else
	{
		// ADC值小于pH7.0对应值，则PH > 7.0
		pH_Value = 70 + ((pH7_ADC_Value - ADC_Value) * 70) / (pH7_ADC_Value - pH4_ADC_Value);
	}
	
	return pH_Value;
}

/**
  * @brief  获取校准后的PH值
  * @param  无
  * @retval PH值(已乘以10，如70表示7.0)
  */
int PH_GetPHValue(void)
{
	unsigned char ADC_Value;
	
	ADC_Value = PH_GetADC();
	
	return PH_GetValue(ADC_Value);
}

/**
  * @brief  PH传感器校准函数
  * @brief  使用两个标准缓冲液进行校准
  * @param  pH4_ADC pH4.0缓冲液对应的ADC值
  * @param  pH7_ADC pH7.0缓冲液对应的ADC值
  * @retval 无
  */
void PH_Calibration(unsigned char pH4_ADC, unsigned char pH7_ADC)
{
	pH4_ADC_Value = pH4_ADC;
	pH7_ADC_Value = pH7_ADC;
}