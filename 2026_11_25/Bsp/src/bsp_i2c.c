#include "bsp_i2c.h"

/**
 * 函    数：I2C写SCL引脚电平
 * 参    数：BitValue 协议层传入的当前需要写入SCL的电平，范围：0~1
 * 返 回 值：无
 * 注意事项：此函数需要用户实现内容，当BitValue为0时，需要置SCL为低电平，当BitValue为1时，需要置SCL为高电平
*/
void i2c_W_SCL(uint8_t BitValue)
{
    GPIO_WriteBit(GPIOB,GPIO_Pin_10,(BitAction)BitValue);//根据BitValue，设置SCL引脚的电平
    delay_us(10);
}

/**
 * 函    数：I2C写SDA引脚电平
 * 参    数：BitValue  协议层传入的当前需要写入SDA的电平，范围：0~1
 * 返 回 值：无
 * 注意事项：此函数需要用户实现内容，当BitValue为0时，需要置SDA为低电平，当BitValue为1时，需要置SDA为高电平
*/
void i2c_W_SDA(uint8_t BitValue)
{
    GPIO_WriteBit(GPIOB,GPIO_Pin_11,(BitAction)BitValue);
    delay_us(10);
}


/**
 * 函    数：I2C读SDA引脚电平
 * 参    数：无
 * 返 回 值：协议层需要得到的当前SDA的电平，范围：0~1
 * 注意事项：此函数需要用户实现内容，当前SDA为低电平时，返回0；当前SDA为高电平时，返回1.
*/
uint8_t i2c_R_SDA(void)
{
    uint8_t BitValue;
    BitValue = GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11);//读取SDA电平
    delay_us(10);//延时10us，防止时序频率超过要求。读取到不稳定的数据
    return BitValue;
}


/**
 * 函    数：I2C初始化
 * 参    数：无
 * 返 回 值：无
 * 注意事项：此函数需要用户实现内容，实现SCL和SDA引脚的初始化
*/
void i2c_Init(void)
{
    //开启时钟
    RCC_APB2PeriphClockCmd(I2C_SCK_PORT,ENABLE);

    //GPIO初始化
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin = GPIO_Mode_AF_OD;            //开漏输出
    GPIO_InitStruct.GPIO_Pin = I2C_SCL_PIN | I2C_SDA_PIN;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(I2C_GPIO_PORT,&GPIO_InitStruct);

    //设置默认电平
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SCL_PIN | I2C_SDA_PIN);//设置PB10和PB11引脚初始化后默认为高电平（释放总线状态）
}


//协议层
/**
 * 函    数：I2C起始
 * 参    数：无
 * 返 回 值：无
*/
void i2c_Start(void)
{
    i2c_W_SDA(1);//释放SDA，确保SDA为高电平
    i2c_W_SCL(1);//释放SCL，确保SCL为高电平
    i2c_W_SDA(0);//在SCL高电平期间，拉低SDA,产生起始信号
    i2c_W_SCL(0);//起始后把SCL也拉低，即为了占用总线，也为了方便总线时序的拼接
}

/**
 * 函    数：I2C终止
 * 参    数：无
 * 返 回值 ：无
*/
void i2c_Stop(void)
{
    i2c_W_SDA(0);//拉低SDA，确保SDA为电平
    i2c_W_SCL(1);//释放SCL，使SCL呈现高电平
    i2c_W_SDA(1);//在SCL高电平期间，释放SDA，产生终止信号
}

/**
 * 函    数：I2C发送一个字节
 * 参    数：Byte 要发送的一个字节数据，范围：0x00~0xFF
 * 返 回 值：无
*/
void i2c_SendByte(uint8_t Byte)
{
    uint8_t i;
    for(i = 0; i < 8; i++)
    {
        //两个
        i2c_W_SDA(!!(Byte & (0x80 >> i)));
        i2c_W_SCL(1);
        i2c_W_SCL(0);
    }
}


/**
 * 函    数：I2C接收一个字节
 * 参    数：无
 * 返 回 值：接收到的一个字节数据，范围：0x00~0xFF
*/
uint8_t i2c_ReceiveByte(void)
{
    uint8_t i,Byte = 0x00;
    i2c_W_SDA(1);

    for(i = 0; i < 8; i++)
    {
        i2c_W_SCL(1);
        if(i2c_R_SDA())
        {
            Byte |= (0x80 >> i);
        }
        i2c_W_SCL(0);
    }
    return Byte;
}

/**
 * 函    数：I2C发送应答
 * 参    数：Byte 要发送的应答位，范围：0~1；0表示应答，1表示非应答
 * 返 回 值：无
*/
void i2c_SendAck(uint8_t AckBit)
{
    i2c_W_SDA(AckBit);   //主机把应答位写入SDA
    i2c_W_SCL(1);        //释放SCL，从机在SCL高电平期间，读取应答位
    i2c_W_SCL(0);        //拉低SCL，开始下一个时序模块
}

/**
 * 函    数：I2C接收应答位
 * 参    数：无
 * 返 回 值：接收到的应答位，范围：0~1；0表示应答，1表示非应答
*/
uint8_t i2c_ReceiveAck(void)
{
    uint8_t AckBit;                                //定义应答位变量
    i2c_W_SDA(1);                                  //接收前，主机先确保释放SDA，避免干扰从机的数据发送
    i2c_W_SCL(1);                                  //释放SCL，主机在是SCL高电平期间读取SDA
    AckBit = i2c_R_SDA();                          //将应答位存储到变量里
    i2c_W_SCL(0);                                  //拉低SCL，开始下一个时序模块
    return AckBit;                                 //返回定义应答位变量
}

