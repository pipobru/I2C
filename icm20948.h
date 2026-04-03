#ifndef ICM20948_H
#define ICM20948_H

#include <stdint.h>

#define ICM20948_ADDR          0x69   // AD0 = HIGH

// Banques de registres
#define ICM20948_REG_BANK_SEL  0x7F

// Bank 0
#define ICM20948_WHO_AM_I      0x00
#define ICM20948_PWR_MGMT_1    0x06
#define ICM20948_ACCEL_XOUT_H  0x2D
#define ICM20948_GYRO_XOUT_H   0x33

typedef struct {
    int16_t ax, ay, az;
    int16_t gx, gy, gz;
} icm20948_data_t;

int  icm20948_whoami(int fd, uint8_t *id);
int  icm20948_init(int fd);
int  icm20948_read(int fd, icm20948_data_t *data);
static int icm20948_select_bank(int fd, uint8_t bank);

#endif
