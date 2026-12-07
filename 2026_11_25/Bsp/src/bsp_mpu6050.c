#include "bsp_mpu6050.h"

//MPU6050的I2C从机地址
#define MPU6050_ADDRESS 0xD0


/**
 * 函    数：MPU6050写寄存器
 * 参    数：RegAddress 寄存器地址，范围：参考MPU6050手册的寄存器描述
 * 参    数：Data 要写入寄存器的数据，范围：0x00~0xFF
 * 返 回 值：无
*/
void mpu6050_WriteReg(uint8_t RegAddress,uint8_t Data)
{
    i2c_Start();                                //I2C起始
    i2c_SendByte(MPU6050_ADDRESS);              //发送从机地址，读写位为0，表示即将写入
    i2c_ReceiveAck();                           //接收应答
    i2c_SendByte(RegAddress);                   //发送寄存器地址
    i2c_ReceiveAck();                           //接收应答
    i2c_SendByte(Data);                         //发送要写入寄存器的数据
    i2c_ReceiveAck();                           //接收应答
    i2c_Stop();                                 //I2C终止
}

/**
 * 函    数：MPU6050读寄存器
 * 参    数：RegAddress 寄存器地址，范围：参考MPU6050手册的寄存器描述
 * 返 回 值：读取寄存器的数据，范围：0x00~0xFF
*/
uint8_t mpu6050_ReadReg(uint8_t RegAddress)
{
    uint8_t Data;

    i2c_Start();                               //I2C起始
    i2c_SendByte(MPU6050_ADDRESS);             //发送从机地址，读写位为0，表示即将写入
    i2c_ReceiveAck();                          //接收应答
    i2c_SendByte(RegAddress);                  //发送寄存器地址
    i2c_ReceiveAck();                          //接收应答

    i2c_Start();                               //I2C重复起始
    i2c_SendByte(MPU6050_ADDRESS | 0x01);      //发送从机地址，读写位为1，表示即将读取
    i2c_ReceiveAck();                          //接收应答
    Data = i2c_ReceiveByte();                  //接收指定寄存器的数据
    i2c_SendAck(1);                            //发送应答，给从机非应答，终止从机的数据输出
    i2c_Stop();                                //I2C终止

    return Data;
}


/**
 * 函    数：MPU6050初始化
 * 参    数：无
 * 返 回 值：无
*/
void mpu6050_Init(void)
{
    i2c_Init();

    //MPU6050 寄存器初始化，需要对照MPU6050手册的寄存器描述配置，此处仅配置了部分重要的寄存器
    mpu6050_WriteReg(MPU6050_PWR_MGMT_1,0x01);    //电源管理寄存器1，取消睡眠模式，选择时钟源为X轴陀螺仪
    mpu6050_WriteReg(MPU6050_PWR_MGMT_2,0x00);    //电源管理寄存器2，保持默认值0，所有轴均不待机
    mpu6050_WriteReg(MPU6050_SMPLRT_DIV,0x09);    //采样频率分频寄存器，配置采样率
    mpu6050_WriteReg(MPU6050_CONFIG,0x06);        //配置寄存器，配置DLPF
    mpu6050_WriteReg(MPU6050_GYRO_CONFIG,0x18);   //陀螺仪配置寄存器，选择满量程为 ±2000°/s
    mpu6050_WriteReg(MPU6050_ACCEL_CONFIG,0x18);  //加速度计配置寄存器，选择满量程为 ±16g
}

/**
 * 函    数：MPU6050获取ID号
 * 参    数：无
 * 返 回 值：MPU6050的ID号
*/
uint8_t mpu6050_GetId(void)
{
    return mpu6050_ReadReg(MPU6050_WHO_AM_I);     //返回WHO_AM_I寄存器的值
}


/**
 * 函    数：MPU6050获取数据
 * 参    数：AccX AccY  AccZ 加速度计X Y Z轴的数据，使得输出参数的形式返回，范围：-32768~32767
 * 参    数：GyroX GyroY GyroZ 陀螺仪X Y Z轴的数据，使得输出参数的形式返回，范围：-32768~32767
 * 返 回 值：无
*/
void mpu6050_GetData(int16_t* AccX,int16_t* AccY,int16_t* AccZ,
                    int* GyroX,int16_t* GyroY,int16_t* GyroZ)
{
    uint8_t DataH,DataL;

    DataH = mpu6050_ReadReg(MPU6050_ACCEL_XOUT_H);   //读取加速度计X轴的高8位数据
    DataL = mpu6050_ReadReg(MPU6050_ACCEL_XOUT_L);   //读取加速度计X轴的低8位数据
    *AccX = (DataH << 8) | DataL;                    //数据拼接，通过输出参数返回

    DataH = mpu6050_ReadReg(MPU6050_ACCEL_YOUT_H);    //读取加速度计Y轴的高8位数据
    DataL = mpu6050_ReadReg(MPU6050_ACCEL_YOUT_L);    //读取加速度计Y轴的低8位数据
    *AccY = (DataH << 8) | DataL;                     //数据拼接，通过输出参数返回

    DataH = mpu6050_ReadReg(MPU6050_ACCEL_ZOUT_H);    //读取加速度计Z轴的高8位数据
    DataL = mpu6050_ReadReg(MPU6050_ACCEL_ZOUT_L);    //读取加速度计Z轴的低8位数据
    *AccZ = (DataH << 8) | DataL;                     //数据拼接，通过输出参数返回

    DataH = mpu6050_ReadReg(MPU6050_GYRO_XOUT_H);     //读取陀螺仪X轴的高8位数据
    DataL = mpu6050_ReadReg(MPU6050_GYRO_XOUT_L);     //读取陀螺仪X轴的低8位数据
    *GyroX = (DataH << 8) | DataL;                    //数据拼接，通过输出参数返回

    DataH = mpu6050_ReadReg(MPU6050_GYRO_YOUT_H);     //读取陀螺仪Y轴的高8位数据
    DataL = mpu6050_ReadReg(MPU6050_GYRO_YOUT_L);     //读取陀螺仪Y轴的低8位数据
    *GyroY = (DataH << 8) | DataL;                    //数据拼接，通过输出参数返回

    DataH = mpu6050_ReadReg(MPU6050_GYRO_ZOUT_H);     //读取陀螺仪Z轴的高8位数据
    DataL = mpu6050_ReadReg(MPU6050_GYRO_ZOUT_L);     //读取陀螺仪Z轴的低8位数据
    *GyroZ = (DataH << 8) | DataL;                    //数据拼接，通过输出参数返回
}
