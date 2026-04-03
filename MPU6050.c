/* MPU6050.c */

#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

#include "/home/bruno/I2C/MPU6050.h"

int mpu6050_whoami(const char *i2c_bus)
{
    int fd = open(i2c_bus, O_RDWR);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    if (ioctl(fd, I2C_SLAVE, MPU6050_ADDR) < 0) {
        perror("ioctl");
        close(fd);
        return -1;
    }

    uint8_t reg = WHO_AM_I_REG;
    if (write(fd, &reg, 1) != 1) {
        perror("write");
        close(fd);
        return -1;
    }

    uint8_t value = 0;
    if (read(fd, &value, 1) != 1) {
        perror("read");
        close(fd);
        return -1;
    }

    close(fd);
    return value;
}