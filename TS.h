#ifndef __TS_H__
#define __TS_H__

/**
  * @brief  浑浊度传感器初始化
  */
void Turbidity_Sensor_Init(void);

/**
  * @brief  读取原始ADC值
  */
unsigned char Turbidity_GetADC(void);

/**
  * @brief  获取浑浊度值(NTU)
  */
unsigned int Turbidity_GetTurbidity(void);

/**
  * @brief  根据ADC值计算浑浊度(NTU)
  */
unsigned int Turbidity_GetValue(unsigned char ADC_Value);

/**
  * @brief  获取原始ADC值（调试用）
  */
unsigned char Turbidity_GetADC_Raw(void);

/**
  * @brief  浑浊度传感器校准
  */
void Turbidity_Calibration(unsigned char Clear_ADC, unsigned char Dirty_ADC);

/**
  * @brief  获取液体清洁度等级
  */
char* Turbidity_GetLevel(unsigned int Turbidity_NTU);

#endif