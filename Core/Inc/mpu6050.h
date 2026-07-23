#ifndef MPU6050_H
#define MPU6050_H

#include "stm32f4xx_hal.h"
#include <stdint.h>

#define MPU6050_ADDR_LOW    (0x68 << 1)
#define MPU6050_ADDR_HIGH   (0x69 << 1)

// registers
#define MPU6050_REG_SMPLRT_DIV   0x19
#define MPU6050_REG_CONFIG       0x1A
#define MPU6050_REG_GYRO_CONFIG  0x1B
#define MPU6050_REG_ACCEL_CONFIG 0x1C
#define MPU6050_REG_ACCEL_XOUT_H 0x3B
#define MPU6050_REG_PWR_MGMT_1   0x6B
#define MPU6050_REG_WHO_AM_I     0x75

typedef enum {
    MPU6050_GYRO_250DPS  = 0x00,
    MPU6050_GYRO_500DPS  = 0x08,
    MPU6050_GYRO_1000DPS = 0x10,
    MPU6050_GYRO_2000DPS = 0x18
} MPU6050_GyroRange;

typedef enum {
    MPU6050_ACCEL_2G  = 0x00,
    MPU6050_ACCEL_4G  = 0x08,
    MPU6050_ACCEL_8G  = 0x10,
    MPU6050_ACCEL_16G = 0x18
} MPU6050_AccelRange;

typedef struct {
    I2C_HandleTypeDef *hi2c;
    uint8_t addr;
    float gyro_scale;    // LSB per dps
    float accel_scale;   // LSB per g
} MPU6050;

typedef struct {
    int16_t ax, ay, az;
    int16_t gx, gy, gz;
    int16_t temp_raw;
} MPU6050_Raw;

typedef struct {
    float ax, ay, az;    // g
    float gx, gy, gz;    // dps
    float temp_c;
} MPU6050_Data;

HAL_StatusTypeDef MPU6050_WriteReg(MPU6050 *dev, uint8_t reg, uint8_t val);
HAL_StatusTypeDef MPU6050_ReadReg(MPU6050 *dev, uint8_t reg, uint8_t *val);
HAL_StatusTypeDef MPU6050_ReadRegs(MPU6050 *dev, uint8_t reg, uint8_t *buf, uint16_t len);

HAL_StatusTypeDef MPU6050_Init(MPU6050 *dev, I2C_HandleTypeDef *hi2c, uint8_t addr,
                               MPU6050_GyroRange g, MPU6050_AccelRange a);
HAL_StatusTypeDef MPU6050_ReadRaw(MPU6050 *dev, MPU6050_Raw *out);
HAL_StatusTypeDef MPU6050_Read(MPU6050 *dev, MPU6050_Data *out);

#endif