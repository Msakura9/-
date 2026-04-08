#include <REGX52.H>
#include "Delay.h"
#include "LCD1602.h"
#include "UT.h"
#include <intrins.h>
#include "DS.h"
#include "ADC.h"
#include "PH.h"
#include "TS.h"

unsigned int distance;
int temperature = 0;
int ph_value = 0;
unsigned char ph_status = 0;  // 液体酸碱性状态：0-酸性，1-中性

// 质量计算相关参数
#define BASE_AREA 100        // 底面积(cm2)
#define LIQUID_DENSITY 1000  // 液体密度(kg/m3)

unsigned int mass = 0;       // 质量值(单位：克 g)
unsigned int turbidity = 0;  // 浑浊度值(NTU)
unsigned char liquid_type = 0;  // 液体类型(由用户根据数据判定)

/**
  * @brief  读取并更新温度值
  * @param  无
  * @retval 读取到的温度值
  */
int Update_Temperature(void)
{
	int temp = 0;
	temp = DS18B20_ReadTemp();
	return temp;
}

/**
  * @brief  读取并更新PH值和液体性质
  * @param  无
  * @retval 读取到的PH值
  */
int Update_PHValue(void)
{
	int ph = 0;
	ph = PH_GetPHValue();
	
	if(ph < 70)
	{
		ph_status = 0;  // 酸性
	}
	else 
	{
		ph_status = 1;  // 中性
	}
	
	return ph;
}

/**
  * @brief  获取液体性质的缩写
  * @param  status 液体性质(0-酸性，1-中性)
  * @retval 返回对应的缩写字符串指针
  */
char* Get_LiquidStatus(unsigned char status)
{
	if(status == 0)
	{
		return "A";  // 酸性
	}
	else 
	{
		return "N";  // 中性
	}
}

/**
  * @brief  获取液体类型的字符串描述
  * @param  liquid_type 液体类型(0-3，由用户定义)
  * @retval 液体类型字符串指针
  */
char* Get_LiquidType(unsigned char liquid_type)
{
	switch(liquid_type)
	{
		case 0:  return "Water   ";   // 水
		case 1:  return "Vinegar ";   // 白醋
		case 2:  return "Saline  ";   // 盐水
		case 3:  return "Milk    ";   // 牛奶
		default: return "Unknown ";   // 未知
	}
}

/**
  * @brief  计算液体质量
  * @brief  质量 = 底面积 × 密度 × 液体高度 / 1000000
  * @param  distance 液体高度(cm)
  * @retval 质量值(单位：克 g)
  */
unsigned int Calculate_Mass(unsigned int distance)
{
	unsigned int mass_g = 0;
	mass_g = (BASE_AREA * distance * LIQUID_DENSITY) / 100000;
	return mass_g;
}

/**
  * @brief  显示模式1：正常信息显示（距离、温度、PH值、质量）
  * @param  distance 距离值(cm)
  * @param  temperature 温度值(°C)
  * @param  ph_value PH值
  * @param  ph_status 液体性质(0-酸性，1-中性)
  * @param  mass 质量值(g)
  * @retval 无
  */
void Display_Mode1(unsigned int distance, int temperature, int ph_value, unsigned char ph_status, unsigned int mass)
{
	int pH_Int = ph_value / 10;
	unsigned char pH_Dec = ph_value % 10;
	
	// 第一行：显示距离、温度、质量
	// 格式: LH:XXcm TP:X°C M:XXXg
	LCD_ShowString(1, 1, "LH:");
	LCD_ShowNum(1, 4, distance, 2);
	LCD_ShowString(1, 6, "cm");
	
	LCD_ShowString(1, 9, "M:");
	if(mass < 1000)
	{
		LCD_ShowNum(1, 11, mass, 3);
	}
	else if(mass < 10000)
	{
		LCD_ShowNum(1, 11, mass / 1000, 1);
		LCD_ShowChar(1, 12, '.');
		LCD_ShowNum(1, 13, (mass % 1000) / 100, 1);
		LCD_ShowString(1, 14, "K");
	}
	else
	{
		LCD_ShowNum(1, 11, mass / 1000, 2);
		LCD_ShowString(1, 13, "K");
	}
	
	// 第二行：显示PH值 温度
	// 格式: PH:X.X(A/N) TP:+XXC
	LCD_ShowString(2, 1, "PH:");
	LCD_ShowNum(2, 4, pH_Int, 1);
	LCD_ShowChar(2, 5, '.');
	LCD_ShowNum(2, 6, pH_Dec, 1);
	LCD_ShowChar(2, 7, Get_LiquidStatus(ph_status)[0]);
	
	LCD_ShowString(2, 9, "TP:");
	LCD_ShowSignedNum(2, 12, temperature, 2);
	LCD_ShowChar(2, 15, 0xDF);
}

/**
  * @brief  显示模式2：PH值、浑浊度和液体类型
  * @brief  第一行显示PH值和浑浊度
  * @brief  第二行仅显示液体类型
  * @param  ph_value PH值
  * @param  ph_status 液体性质(0-酸性，1-中性)
  * @param  turbidity 浑浊度值(NTU)
  * @param  liquid_type 液体类型(0-3)
  * @retval 无
  */
void Display_Mode2(int ph_value, unsigned char ph_status, unsigned int turbidity, unsigned char liquid_type)
{
	int pH_Int = ph_value / 10;
	unsigned char pH_Dec = ph_value % 10;
	
	// 第一行：显示PH值 浑浊度
	// 格式: PH:X.X(A/N) T:XXX
	LCD_ShowString(1, 1, "PH:");
	LCD_ShowNum(1, 4, pH_Int, 1);
	LCD_ShowChar(1, 5, '.');
	LCD_ShowNum(1, 6, pH_Dec, 1);
	LCD_ShowChar(1, 7, Get_LiquidStatus(ph_status)[0]);
	
	LCD_ShowString(1, 9, "T:");
	LCD_ShowNum(1, 11, turbidity, 3);
	
	// 第二行：仅显示液体类型
	// 格式: Type:XXXXXXXX
	LCD_ShowString(2, 1, "Type:");
	LCD_ShowString(2, 6, Get_LiquidType(liquid_type));
}

/**
  * @brief  显示模式3：仅显示PH值
  * @brief  第一行仅显示PH值
  * @brief  第二行为空或显示说明信息
  * @param  ph_value PH值
  * @param  ph_status 液体性质(0-酸性，1-中性)
  * @retval 无
  */
void Display_Mode3(int ph_value, unsigned char ph_status)
{
	int pH_Int = ph_value / 10;
	unsigned char pH_Dec = ph_value % 10;
	
	// 第一行：仅显示PH值
	// 格式: PH Value: X.X (A/N)
	LCD_ShowString(1, 1, "PH Value:");
	LCD_ShowNum(1, 10, pH_Int, 1);
	LCD_ShowChar(1, 11, '.');
	LCD_ShowNum(1, 12, pH_Dec, 1);
	LCD_ShowChar(1, 13, ' ');
	LCD_ShowChar(1, 14, '(');
	LCD_ShowChar(1, 15, Get_LiquidStatus(ph_status)[0]);
	LCD_ShowChar(1, 16, ')');
	
	// 第二行：空白或显示说明
	// 格式: (留空或显示其他信息)
	LCD_ShowString(2, 1, "                ");
}

void main(void)
{
	unsigned int count = 0;
	unsigned int ph_count = 0;	
	unsigned int turbidity_count = 0;
	unsigned char display_mode = 0;  // 0-模式1，1-模式2，2-模式3
	
	while(1)
	{
		// P3_1按键启动系统
		if(P3_1 == 0)
		{
			Delay(20);
			while(P3_1 == 0);
			Delay(20);
			
			// 初始化所有模块
			UT_Init();
			LCD_Init();
			PH_Sensor_Init();
			Turbidity_Sensor_Init();
			
			Delay(500);
			
			LCD_Clear();
			Delay(100);
			
			ph_status = 1;
			display_mode = 0;
			liquid_type = 0;  // 默认显示Water
			
			while(1)
			{
				// 读取超声波距离
				UT_Trig();
				distance = Measure();
				
				// 计算液体质量
				mass = Calculate_Mass(distance);
				
				// 每读取5次距离，读取一次温度
				count++;
				if(count >= 5)
				{
					temperature = Update_Temperature();
					count = 0;
				}
				
				// 每读取10次距离，读取一次PH值
				ph_count++;
				if(ph_count >= 10)
				{
					ph_value = Update_PHValue();
					ph_count = 0;
				}
				
				// 每读取15次距离，读取一次浑浊度
				turbidity_count++;
				if(turbidity_count >= 15)
				{
					turbidity = Turbidity_GetTurbidity();
					turbidity_count = 0;
				}
				
				// 根据显示模式显示不同信息
				if(display_mode == 0)
				{
					Display_Mode1(distance, temperature, ph_value, ph_status, mass);
				}
				else if(display_mode == 1)
				{
					Display_Mode2(ph_value, ph_status, turbidity, liquid_type);
				}
				else if(display_mode == 2)
				{
					Display_Mode3(ph_value, ph_status);
				}
				
				// 距离小于100cm时报警
				if(distance < 100)
				{
					P2_2 = 1;
				}
				else
				{
					P2_2 = 0;
				}
				
				// P3_2按键切换为模式2
				if(P3_2 == 0)
				{
					Delay(20);
					if(P3_2 == 0)
					{
						display_mode = 1;
						
						LCD_Clear();
						Delay(50);
						
						while(P3_2 == 0);
						Delay(20);
					}
				}
				
				// P3_3按键切换为模式3
				if(P3_3 == 0)
				{
					Delay(20);
					if(P3_3 == 0)
					{
						display_mode = 2;
						
						LCD_Clear();
						Delay(50);
						
						while(P3_3 == 0);
						Delay(20);
					}
				}
				
				Delay(20);
			}
		}
	}
}