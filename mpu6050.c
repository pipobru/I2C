#include "mpu6050.h"
#include "i2c_utils.h"
#include <stdio.h>

int mpu6050_whoami(int fd, uint8_t *id)
{
    if (i2c_read_reg(fd, MPU6050_REG_WHOAMI, id) < 0)
        return -1;
    return 0;
}

int mpu6050_init(int fd)
{
    // Sortir du sleep : écrire 0 dans PWR_MGMT_1
    if (i2c_write_reg(fd, MPU6050_REG_PWR_MGMT_1, 0x00) < 0)
        return -1;

    // Tu peux ajouter ici config filtres, ranges, etc.

    return 0;
}

static int16_t make_int16(uint8_t hi, uint8_t lo)
{
    return (int16_t)((hi << 8) | lo);
}

int mpu6050_read(int fd, mpu6050_data_t *data)
{
    uint8_t buf[14];

    if (i2c_read_bytes(fd, MPU6050_REG_ACCEL_XOUT_H, buf, 14) < 0)
        return -1;

    data->ax = make_int16(buf[0],  buf[1]);
    data->ay = make_int16(buf[2],  buf[3]);
    data->az = make_int16(buf[4],  buf[5]);
    // buf[6], buf[7] = température (optionnel)
    data->gx = make_int16(buf[8],  buf[9]);
    data->gy = make_int16(buf[10], buf[11]);
    data->gz = make_int16(buf[12], buf[13]);

    return 0;
}
float mpu6050_accel_to_g(int16_t raw, float sensitivity)
{
    return (float)raw / sensitivity;
}
float mpu6050_gyro_to_dps(int16_t raw, float sensitivity)
{
    return (float)raw / sensitivity;
}
