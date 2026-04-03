#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>

#define MPU6050_ADDR       0x68

#define MPU6050_REG_WHOAMI 0x75
#define MPU6050_REG_PWR_MGMT_1 0x6B
#define MPU6050_REG_ACCEL_XOUT_H 0x3B
#define MPU6050_REG_GYRO_XOUT_H  0x43

typedef struct {
    int16_t ax, ay, az;
    int16_t gx, gy, gz;
} mpu6050_data_t;

int  mpu6050_init(int fd);
int  mpu6050_whoami(int fd, uint8_t *id);
int  mpu6050_read(int fd, mpu6050_data_t *data);
float mpu6050_accel_to_g(int16_t raw, float sensitivity);
float mpu6050_gyro_to_dps(int16_t raw, float sensitivity);

#endif