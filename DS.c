#include <REGX52.H>

// 引脚配置
sbit DS18B20_DQ = P3^7;  // DS18B20数据线

// DS18B20命令定义
#define DS18B20_SKIP_ROM    0xCC   // 忽略ROM命令
#define DS18B20_CONVERT_T   0x44   // 温度转换命令
#define DS18B20_READ_PAD    0xBE   // 读暂存器命令
#define DS18B20_WRITE_PAD   0x4E   // 写暂存器命令

/**
  * @brief  DS18B20延时函数，12MHz调用可延时1us
  * @param  无
  * @retval 无
  */
void DS18B20_Delay_us(unsigned int us)
{
	unsigned int i;
	for(i=0;i<us;i++);
}

/**
  * @brief  DS18B20延时函数，12MHz调用可延时1ms
  * @param  ms 毫秒数
  * @retval 无
  */
void DS18B20_Delay_ms(unsigned int ms)
{
	unsigned int i, j;
	for(i=0; i<ms; i++)
		for(j=0; j<123; j++);
}

/**
  * @brief  DS18B20初始化函数
  * @brief  发送复位脉冲，等待从机应答
  * @param  无
  * @retval 初始化是否成功，1成功，0失败
  */
bit DS18B20_Init(void)
{
	unsigned char Retry = 0;
	
	// 发送复位脉冲
	DS18B20_DQ = 1;
	DS18B20_Delay_us(5);
	DS18B20_DQ = 0;
	DS18B20_Delay_us(500);  // 至少480us
	DS18B20_DQ = 1;
	DS18B20_Delay_us(10);
	
	// 等待从机拉低总线
	while(DS18B20_DQ && Retry < 100)
	{
		Retry++;
		DS18B20_Delay_us(1);
	}
	
	DS18B20_Delay_us(500);
	
	if(Retry >= 100)
		return 0;  // 初始化失败
	else
		return 1;  // 初始化成功
}

/**
  * @brief  DS18B20写一字节数据
  * @brief  通过时序脉冲实现串行写入
  * @param  Byte 要写入的字节数据
  * @retval 无
  */
void DS18B20_WriteByte(unsigned char Byte)
{
	unsigned char i = 0;
	
	for(i=0; i<8; i++)
	{
		DS18B20_DQ = 0;
		DS18B20_Delay_us(5);
		
		// 写入位数据
		if(Byte & (0x01 << i))
			DS18B20_DQ = 1;
		else
			DS18B20_DQ = 0;
		
		DS18B20_Delay_us(45);
		DS18B20_DQ = 1;
		DS18B20_Delay_us(10);
	}
}

/**
  * @brief  DS18B20读一字节数据
  * @brief  通过采样时序脉冲实现串行读取
  * @param  无
  * @retval 读取的字节数据
  */
unsigned char DS18B20_ReadByte(void)
{
	unsigned char i = 0;
	unsigned char Byte = 0;
	
	for(i=0; i<8; i++)
	{
		DS18B20_DQ = 0;
		DS18B20_Delay_us(5);
		DS18B20_DQ = 1;
		DS18B20_Delay_us(5);
		
		// 采样位数据
		if(DS18B20_DQ)
			Byte |= (0x01 << i);
		
		DS18B20_Delay_us(50);
	}
	
	return Byte;
}

/**
  * @brief  DS18B20读取温度（整数部分）
  * @brief  12位分辨率，范围-55~125°C，精度1°C
  * @param  无
  * @retval 温度值（单位°C）
  */
int DS18B20_ReadTemp(void)
{
	unsigned char TempL = 0;   // 温度低字节
	unsigned char TempH = 0;   // 温度高字节
	int Temp = 0;
	
	// 初始化DS18B20
	if(!DS18B20_Init())
		return 0;  // 初始化失败
	
	// 发送温度转换命令
	DS18B20_WriteByte(DS18B20_SKIP_ROM);   // 忽略ROM
	DS18B20_WriteByte(DS18B20_CONVERT_T);  // 温度转换
	
	DS18B20_Delay_ms(750);  // 等待转换完成（12位精度需750ms）
	
	// 读取温度数据
	if(!DS18B20_Init())
		return 0;
	
	DS18B20_WriteByte(DS18B20_SKIP_ROM);
	DS18B20_WriteByte(DS18B20_READ_PAD);   // 读暂存器
	
	TempL = DS18B20_ReadByte();  // 读取低字节
	TempH = DS18B20_ReadByte();  // 读取高字节
	
	// 合并温度数据
	Temp = (TempH << 8) | TempL;
	
	// 右移4位，舍弃小数部分
	Temp = Temp >> 4;
	
	return Temp;
}

/**
  * @brief  DS18B20读取温度（高精度，包含小数部分）
  * @brief  12位分辨率，精度0.0625°C
  * @param  无
  * @retval 温度值乘以100（如2325表示23.25°C）
  */
int DS18B20_ReadTempFloat(void)
{
	unsigned char TempL = 0;
	unsigned char TempH = 0;
	int Temp = 0;
	unsigned char Frac = 0;
	
	// 初始化DS18B20
	if(!DS18B20_Init())
		return 0;
	
	// 发送温度转换命令
	DS18B20_WriteByte(DS18B20_SKIP_ROM);
	DS18B20_WriteByte(DS18B20_CONVERT_T);
	
	DS18B20_Delay_ms(750);
	
	// 读取温度数据
	if(!DS18B20_Init())
		return 0;
	
	DS18B20_WriteByte(DS18B20_SKIP_ROM);
	DS18B20_WriteByte(DS18B20_READ_PAD);
	
	TempL = DS18B20_ReadByte();
	TempH = DS18B20_ReadByte();
	
	// 合并温度数据
	Temp = (TempH << 8) | TempL;
	
	// 提取小数部分（低4位）
	Frac = (Temp & 0x0F) * 625 / 1000;  // 0.0625°C转换为整数
	
	// 整数部分 + 小数部分
	Temp = (Temp >> 4) * 100 + Frac;
	
	return Temp;
}