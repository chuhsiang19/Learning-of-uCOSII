#include "bsp_oled.h"
#include "bsp_oled_font.h"

void oled_I2C_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8;
    GPIO_Init(GPIOB,&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
    GPIO_Init(GPIOB,&GPIO_InitStruct);

    OLED_W_SCL(1);
    OLED_W_SDA(1);
}


void oled_I2C_Start(void)
{
    OLED_W_SDA(1);
    OLED_W_SCL(1);
    OLED_W_SDA(0);
    OLED_W_SCL(0);
}

void oled_I2C_Stop(void)
{
    OLED_W_SDA(0);
    OLED_W_SCL(1);
    OLED_W_SDA(1);
}

/**
*@brief: I2C发送一个字节
*@parameter: Byte 要发送的一个字节
*@return: 无
*/
void oled_I2C_SendByte(uint8_t Byte)
{
    uint8_t i;
    for(i = 0; i < 8; i++)
    {
        OLED_W_SDA(!!(Byte & (0x80 >> i)));
        OLED_W_SCL(1);
        OLED_W_SCL(0);
    }

    OLED_W_SCL(1);
    OLED_W_SCL(0);
}

/**
*@brief: OLED写命令
*@parameter: Command 要写入的命令
*@return: 无
*/
void oled_WriteCommand(uint8_t Command)
{
    oled_I2C_Start();
    oled_I2C_SendByte(0x78);//从机地址
    oled_I2C_SendByte(0x00);//写命令
    oled_I2C_SendByte(Command);
    oled_I2C_Stop();
}

/**
*@brief: OLED 写数据
*@parameter: Data 要写入的数据
*@return: 无
*/
void oled_WriteData(uint8_t Data)
{
    oled_I2C_Start();
    oled_I2C_SendByte(0x78);//从机地址
    oled_I2C_SendByte(0x40);//写数据
    oled_I2C_SendByte(Data);
    oled_I2C_Stop();
}

/**
 * @brief: OLED设置光标位置
 * @parameter: Y 以左上角为原点，向下方的坐标，范围：0~7
 * @parameter: X 以左上角为原点，向右方向的坐标，范围：0~127
 * @return: 无
*/
void oled_SetCursor(uint8_t Y,uint8_t X)
{
    oled_WriteCommand(0xB0 | Y);//设置Y位置
    oled_WriteCommand(0x10 | ((X & 0xF0) >> 4));//设置X位置高4位
    oled_WriteCommand(0x00 | (X & 0x0F));//设置X位置低4位
}

/**
 * @brief: OLED清屏
 * @parameter: 无
 * @return: 无
*/
void oled_Clear(void)
{
    uint8_t i,j;
    for(i = 0; i < 8; i++)
    {
        oled_SetCursor(i,0);
        for(j = 0; j < 128; j++)
        {
            oled_WriteData(0x00);
        }
    }
}

void oled_Init(void)
{
    uint32_t i,j;
    //上电延时
    for(i = 0; i < 1000; i++)
    {
        for(j = 0; i < 1000; j++);
    }

    //端口初始化
    oled_I2C_Init();
    //关闭显示
    oled_WriteCommand(0xAE);
    //设置显示时钟分频/振荡器频率
    oled_WriteCommand(0xD5);
    oled_WriteCommand(0x80);
    //设置多路复用率
    oled_WriteCommand(0xA8);
    oled_WriteCommand(0x3F);
    //设置显示偏移
    oled_WriteCommand(0xD3);
    oled_WriteCommand(0x00);
    //设置显示开始行
    oled_WriteCommand(0x40);

    //设置左右方向，0xA1正常，0xA0左右反置
    oled_WriteCommand(0xA1);
    //设置上下方向，0xC8正常，0xC0上下反置
    oled_WriteCommand(0xC8);

    //设置COM引脚硬件配置
    oled_WriteCommand(0xDA);
    oled_WriteCommand(0x12);

    //设置对比度控制
    oled_WriteCommand(0x81);
    oled_WriteCommand(0xCF);
    //设置预充电周期
    oled_WriteCommand(0xD9);
    oled_WriteCommand(0xF1);
    //设置VCOMH取消选择级别
    oled_WriteCommand(0xDB);
    oled_WriteCommand(0x30);
    //设置整个显示打开/关闭
    oled_WriteCommand(0xA4);
    //设置正常/倒转显示
    oled_WriteCommand(0xA6);
    //设置充电泵
    oled_WriteCommand(0x8D);
    oled_WriteCommand(0x14);
    //开启显示
    oled_WriteCommand(0xAF);
    //OLED清屏
    oled_Clear();
}

/**
 * @brief: OLED显示一个字符
 * @parameter: Line 行位置，范围：1~4
 * @parameter: Column 列位置，范围：1~16
 * @parameter: Char 要显示的一个字符，范围：ASCII可见字符
*/
void oled_ShowChar(uint8_t Line,uint8_t Column,char Char)
{
    uint8_t i;
    oled_SetCursor((Line - 1) * 2, (Column - 1) * 8);//设置光标位置在上半部分
    for(i = 0; i < 8; i++)
    {
        oled_WriteData(oled_F8x16[Char - ' '][i]);//显示上半部分内容
    }
    oled_SetCursor((Line - 1) * 2 + 1, (Column - 1) * 8);//设置光标位置在下半部分
    for(i = 0; i < 8; i++)
    {
        oled_WriteData(oled_F8x16[Char - ' '][i + 8]);//显示下半部分内容
    }
}

/**
 * @brief: OLED显示一个字符串
 * @parameter: Line 行位置，范围：1~4
 * @parameter: Column 列位置，范围：1~16
 * @parameter: String 要显示的字符串
*/
void oled_ShowString(uint8_t Line,uint8_t Column,char* String)
{
    uint8_t i = 0;
    for(i = 0; String[i] != '\0'; i++)
    {
        oled_ShowChar(Line,Column+i,String[i]);
    }
}

/**
 * @brief: OLED 次方函数
 * @return: 返回值等于X的Y次方
*/
uint32_t oled_Pow(uint32_t X,uint32_t Y)
{
    uint32_t Result = 1;
    while(Y--)
    {
        Result *= X;
    }
    return Result;
}

/**
 * @brief: OLED 显示数字（十进制，正数)
 * @parameter: Line 起始行位置，范围：1~4
 * @parameter: Column 起始列位置，范围：1~16
 * @parameter: Number 要显示的数字，范围：0~4294967295
 * @parameter: Length 要显示数字的长度，范围：1~10
 * @return: 无
*/
void oled_ShowNum(uint8_t Line,uint8_t Column,uint32_t Number,uint8_t Length)
{
    uint8_t i;
    for(i = 0; i < Length; i++)
    {
        oled_ShowChar(Line,Column+i,Number/oled_Pow(10,Length-i-1)%10 + '0');
    }
}

/**
 * @brief: OLED 显示数字（十进制，有符号)
 * @parameter: Line 起始行位置，范围：1~4
 * @parameter: Column 起始列位置，范围：1~16
 * @parameter: Number 要显示的数字，范围：-2147483648~2147483647
 * @parameter: Length 要显示数字的长度，范围：1~10
 * @return: 无
*/
void oled_ShowSignedNum(uint8_t Line,uint8_t Column,int32_t Number,uint8_t Length)
{
    uint8_t i;
    uint32_t Number1;
    if(Number >= 0)
    {
        oled_ShowChar(Line,Column,'+');
        Number1 = Number;
    }else{
        oled_ShowChar(Line,Column,'-');
        Number1 = -Number;
    }

    for(i = 0; i < Length; i++)
    {
        oled_ShowChar(Line,Column+i+1,Number1/oled_Pow(10,Length-i-1)%10 + '0');
    }
}


/**
 * @brief: OLED 显示数字（十六进制，正数）
 * @parameter: Line 起始行位置，范围：1~4
 * @parameter: Column 起始列位置，范围：1~16
 * @parameter: Number 要显示的数字，范围：0~0xFFFFFFFF
 * @parameter: Length 要显示数字的长度，范围：1~8
 * @return: 无
*/
void oled_ShowHexNum(uint8_t Line,uint8_t Column,uint32_t Number,uint8_t Length)
{
    uint8_t i, SingleNumber;
    for(i = 0; i < Length; i++)
    {
        SingleNumber = Number / oled_Pow(16,Length-i-1)%16;
        if(SingleNumber < 10)
        {
            oled_ShowChar(Line,Column+i,SingleNumber+'0');
        }else{
            oled_ShowChar(Line,Column+i,SingleNumber-10+'A');
        }

    }
}


/**
 * @brief: OLED 显示数字（二进制，正数）
 * @parameter: Line 起始行位置，范围：1~4
 * @parameter: Column 起始列位置，范围：1~16
 * @parameter: Number 要显示的数字，范围：0~1111 1111 1111 1111
 * @parameter: Length 要显示数字的长度，范围：1~16
 * @return: 无
*/
void oled_ShowBinNum(uint8_t Line,uint8_t Column,uint32_t Number,uint8_t Length)
{
    uint8_t i;
    for(i = 0; i < Length; i++)
    {
        oled_ShowChar(Line,Column+i,Number/oled_Pow(2,Length-i-1)%2 + '0');
    }
}

