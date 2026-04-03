#ifndef I2C_UTILS_H
#define I2C_UTILS_H

#include <stdint.h>

int  i2c_open(const char *bus, uint8_t addr);
int  i2c_write_reg(int fd, uint8_t reg, uint8_t value);
int  i2c_read_reg(int fd, uint8_t reg, uint8_t *value);
int  i2c_read_bytes(int fd, uint8_t reg, uint8_t *buf, uint8_t len);

#endif