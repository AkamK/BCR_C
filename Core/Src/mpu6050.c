/*
 * mpu6050.c
 *
 *  Created on: Jul 22, 2026
 *      Author: Akam Khinda
 */


#include "mpu6050.h"

#define MPU6050_TIMEOUT 100

HAL_StatusTypeDef MPU6050_WriteReg(MPU6050 *dev, uint8_t reg, uint8_t val)
{
    return HAL_I2C_Mem_Write(dev->hi2c, dev->addr, reg,
                             I2C_MEMADD_SIZE_8BIT, &val, 1, MPU6050_TIMEOUT);
}

HAL_StatusTypeDef MPU6050_ReadReg(MPU6050 *dev, uint8_t reg, uint8_t *val)
{
    return HAL_I2C_Mem_Read(dev->hi2c, dev->addr, reg,
                            I2C_MEMADD_SIZE_8BIT, val, 1, MPU6050_TIMEOUT);
}

HAL_StatusTypeDef MPU6050_ReadRegs(MPU6050 *dev, uint8_t reg, uint8_t *buf, uint16_t len)
{
    return HAL_I2C_Mem_Read(dev->hi2c, dev->addr, reg,
                            I2C_MEMADD_SIZE_8BIT, buf, len, MPU6050_TIMEOUT);
}

HAL_StatusTypeDef MPU6050_Init(MPU6050 *dev, I2C_HandleTypeDef *hi2c, uint8_t addr,
                               MPU6050_GyroRange g, MPU6050_AccelRange a)
{
    HAL_StatusTypeDef st;
    uint8_t who;

    dev->hi2c = hi2c;
    dev->addr = addr;

    st = MPU6050_ReadReg(dev, MPU6050_REG_WHO_AM_I, &who);
    if (st != HAL_OK) return st;
    if (who != 0x68) return HAL_ERROR;

    st = MPU6050_WriteReg(dev, MPU6050_REG_PWR_MGMT_1, 0x01);  // wake, clk = gyro X PLL
    if (st != HAL_OK) return st;
    HAL_Delay(50);

    st = MPU6050_WriteReg(dev, MPU6050_REG_SMPLRT_DIV, 0x07);  // 1 kHz / 8 = 125 Hz
    if (st != HAL_OK) return st;

    st = MPU6050_WriteReg(dev, MPU6050_REG_CONFIG, 0x03);      // DLPF ~44 Hz
    if (st != HAL_OK) return st;

    st = MPU6050_WriteReg(dev, MPU6050_REG_GYRO_CONFIG, (uint8_t)g);
    if (st != HAL_OK) return st;

    st = MPU6050_WriteReg(dev, MPU6050_REG_ACCEL_CONFIG, (uint8_t)a);
    if (st != HAL_OK) return st;

    switch (g) {
        case MPU6050_GYRO_250DPS:  dev->gyro_scale = 131.0f; break;
        case MPU6050_GYRO_500DPS:  dev->gyro_scale = 65.5f;  break;
        case MPU6050_GYRO_1000DPS: dev->gyro_scale = 32.8f;  break;
        case MPU6050_GYRO_2000DPS: dev->gyro_scale = 16.4f;  break;
    }
    switch (a) {
        case MPU6050_ACCEL_2G:  dev->accel_scale = 16384.0f; break;
        case MPU6050_ACCEL_4G:  dev->accel_scale = 8192.0f;  break;
        case MPU6050_ACCEL_8G:  dev->accel_scale = 4096.0f;  break;
        case MPU6050_ACCEL_16G: dev->accel_scale = 2048.0f;  break;
    }

    return HAL_OK;
}

HAL_StatusTypeDef MPU6050_ReadRaw(MPU6050 *dev, MPU6050_Raw *out)
{
    uint8_t buf[14];
    HAL_StatusTypeDef st = MPU6050_ReadRegs(dev, MPU6050_REG_ACCEL_XOUT_H, buf, 14);
    if (st != HAL_OK) return st;

    out->ax       = (int16_t)((buf[0]  << 8) | buf[1]);
    out->ay       = (int16_t)((buf[2]  << 8) | buf[3]);
    out->az       = (int16_t)((buf[4]  << 8) | buf[5]);
    out->temp_raw = (int16_t)((buf[6]  << 8) | buf[7]);
    out->gx       = (int16_t)((buf[8]  << 8) | buf[9]);
    out->gy       = (int16_t)((buf[10] << 8) | buf[11]);
    out->gz       = (int16_t)((buf[12] << 8) | buf[13]);

    return HAL_OK;
}

HAL_StatusTypeDef MPU6050_Read(MPU6050 *dev, MPU6050_Data *out)
{
    MPU6050_Raw r;
    HAL_StatusTypeDef st = MPU6050_ReadRaw(dev, &r);
    if (st != HAL_OK) return st;

    out->ax = r.ax / dev->accel_scale;
    out->ay = r.ay / dev->accel_scale;
    out->az = r.az / dev->accel_scale;
    out->gx = r.gx / dev->gyro_scale;
    out->gy = r.gy / dev->gyro_scale;
    out->gz = r.gz / dev->gyro_scale;
    out->temp_c = (r.temp_raw / 340.0f) + 36.53f;

    return HAL_OK;
}
