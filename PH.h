#ifndef __PH_H__
#define __PH_H__

/**
  * @brief  PH传感器初始化
  * @param  无
  * @retval 无
  */
void PH_Sensor_Init(void);

/**
  * @brief  读取原始ADC值
  * @param  无
  * @retval ADC值(0-255)
  */
unsigned char PH_GetADC(void);

/**
  * @brief  根据ADC值计算PH值
  * @brief  PH-4502C输出范围: 0-3.3V 对应 PH 0-14
  * @param  ADC_Value ADC原始值(0-255)
  * @retval PH值(已乘以10，如70表示7.0)
  */
int PH_GetValue(unsigned char ADC_Value);

/**
  * @brief  获取校准后的PH值
  * @brief  已进行多次采样平均和温度补偿
  * @param  无
  * @retval PH值(已乘以10，如70表示7.0)
  */
int PH_GetPHValue(void);

/**
  * @brief  PH传感器校准函数
  * @brief  校准两个标准缓冲液(pH4.0和pH7.0)
  * @param  pH4_ADC pH4.0缓冲液对应的ADC值
  * @param  pH7_ADC pH7.0缓冲液对应的ADC值
  * @retval 无
  */
void PH_Calibration(unsigned char pH4_ADC, unsigned char pH7_ADC);

#endif