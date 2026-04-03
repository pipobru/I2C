#pragma once

#define MPU6050_ADDR     0x68
#define WHO_AM_I_REG     0x75

int mpu6050_whoami(const char *i2c_bus);