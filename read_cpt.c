#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include "/home/bruno/I2C/MPU6050.h"


int main(void)
{
    int who = mpu6050_whoami("/dev/i2c-1");

    if (who < 0) {
        printf("Erreur de communication I2C\n");
        return 1;
    }

    printf("WHO_AM_I = 0x%02X\n", who);

    if (who == 0x68)
        printf("MPU-6050 détecté correctement\n");
    else
        printf("Valeur inattendue\n");

    return 0;
}