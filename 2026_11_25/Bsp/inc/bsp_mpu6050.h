#ifndef __BSP_MPU6050_H
#define __BSP_MPU6050_H

#include "bsp.h"

void mpu6050_WriteReg(uint8_t RegAddress,uint8_t Data);
uint8_t mpu6050_ReadReg(uint8_t RegAddress);

void mpu6050_Init(void);
uint8_t mpu6050_GetId(void);
void mpu6050_GetData(int16_t* AccX,int16_t* AccY,int16_t* AccZ,int* GyroX,int16_t* GyroY,int16_t* GyroZ);


#endif
