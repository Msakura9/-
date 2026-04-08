#ifndef __DS_H__
#define __DS_H__
#include <REGX52.H>
#include <intrins.h>  


/**
  * @brief  DS18B20初始化
  * @param  无
  * @retval 初始化是否成功，1成功，0失败
  */
bit DS18B20_Init(void);

/**
  * @brief  DS18B20写一字节数据
  * @param  Byte 要写入的字节数据
  * @retval 无
  */
void DS18B20_WriteByte(unsigned char Byte);

/**
  * @brief  DS18B20读一字节数据
  * @param  无
  * @retval 读取的字节数据
  */
unsigned char DS18B20_ReadByte(void);

/**
  * @brief  DS18B20读取温度（整数部分，范围-55~125°C）
  * @param  无
  * @retval 温度值（单位°C）
  */
int DS18B20_ReadTemp(void);

/**
  * @brief  DS18B20读取温度（高精度，包含小数部分）
  * @param  无
  * @retval 温度值乘以100（如2325表示23.25°C）
  */
int DS18B20_ReadTempFloat(void);

#endif

	