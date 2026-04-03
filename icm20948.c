#include "icm20948.h"
#include "i2c_utils.h"
#include <stdio.h>

static int16_t make_int16(uint8_t hi, uint8_t lo)
{
    return (int16_t)((hi << 8) | lo);
}

static int icm20948_select_bank(int fd, uint8_t bank)
{
    return i2c_write_reg(fd, ICM20948_REG_BANK_SEL, bank << 4);
}


int icm20948_whoami(int fd, uint8_t *id)
{
    icm20948_select_bank(fd, 0);
    return i2c_read_reg(fd, ICM20948_WHO_AM_I, id);
}

int icm20948_init(int fd)
{
    uint8_t id;

    // WHO_AM_I
    icm20948_select_bank(fd, 0);
    if (i2c_read_reg(fd, 0x00, &id) < 0)
        return -1;

    if (id != 0xEA) {
        printf("ICM20948 non détecté (WHO_AM_I = 0x%02X)\n", id);
        return -1;
    }

    // Sortir du sleep
    i2c_write_reg(fd, 0x06, 0x01);

    // -------------------------
    // CONFIG ACCEL (Bank 2)
    // -------------------------
    icm20948_select_bank(fd, 2);
    i2c_write_reg(fd, 0x14,
        (1 << 5) |   // FS_SEL = ±4g
        (3 << 3) |   // DLPF = 17 Hz
        (1)          // ODR = 225 Hz
    );

    // -------------------------
    // CONFIG GYRO (Bank 2)
    // -------------------------
    i2c_write_reg(fd, 0x01,
        (2 << 5) |   // FS_SEL = ±1000 dps
        (3 << 3) |   // DLPF = 17 Hz
        (1)          // ODR = 225 Hz
    );

    // Retour Bank 0
    icm20948_select_bank(fd, 0);

    return 0;
}

int icm20948_read(int fd, icm20948_data_t *d)
{
    uint8_t buf[12];

    icm20948_select_bank(fd, 0);

    // Accéléro
    if (i2c_read_bytes(fd, 0x2D, buf, 6) < 0)
        return -1;

    d->ax = (int16_t)((buf[0] << 8) | buf[1]);
    d->ay = (int16_t)((buf[2] << 8) | buf[3]);
    d->az = (int16_t)((buf[4] << 8) | buf[5]);

    // Gyro
    if (i2c_read_bytes(fd, 0x33, buf, 6) < 0)
        return -1;

    d->gx = (int16_t)((buf[0] << 8) | buf[1]);
    d->gy = (int16_t)((buf[2] << 8) | buf[3]);
    d->gz = (int16_t)((buf[4] << 8) | buf[5]);

    return 0;
}
