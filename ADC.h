#ifndef __ADC_H__
#define __ADC_H__

/**
  * @brief  ADC0832初始化
  */
void ADC0832_Init(void);

/**
  * @brief  ADC0832读取CH0通道的模拟值
  */
unsigned char ADC0832_Read(void);

/**
  * @brief  ADC0832读取CH1通道的模拟值
  */
unsigned char ADC0832_Read_CH1(void);

/**
  * @brief  ADC0832读取CH0通道多次求平均值
  */
unsigned char ADC0832_ReadAverage(unsigned char Count);

/**
  * @brief  ADC0832读取CH1通道多次求平均值
  */
unsigned char ADC0832_ReadAverage_CH1(unsigned char Count);

#endif