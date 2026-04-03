#include <stdio.h>
#include <unistd.h>
#include "i2c_utils.h"
#include "mpu6050.h"
#include "icm20948.h"
#include "utils.h"

int main(void)
{
    int fd_mpu = i2c_open("/dev/i2c-1", MPU6050_ADDR);
    int fd_icm = i2c_open("/dev/i2c-1", ICM20948_ADDR);

    uint8_t id;

    // Test MPU6050
    mpu6050_whoami(fd_mpu, &id);
    printf("MPU6050 WHO_AM_I = 0x%02X\n", id);

    // Test ICM20948
    icm20948_whoami(fd_icm, &id);
    printf("ICM20948 WHO_AM_I = 0x%02X\n", id);

    mpu6050_init(fd_mpu);
    icm20948_init(fd_icm);

    mpu6050_data_t mpu;
    icm20948_data_t icm;

    while (1) {
        mpu6050_read(fd_mpu, &mpu);
        icm20948_read(fd_icm, &icm);

        /*
        * Pour l'ICM
        */
        float icm_ax = icm_accel_to_g(icm.ax);
        float icm_ay = icm_accel_to_g(icm.ay);
        float icm_az = icm_accel_to_g(icm.az);

        float icm_gx = icm_gyro_to_dps(icm.gx);
        float icm_gy = icm_gyro_to_dps(icm.gy);
        float icm_gz = icm_gyro_to_dps(icm.gz);

        float icm_pitch = compute_pitch(icm_ax, icm_ay, icm_az);
        float icm_roll  = compute_roll(icm_ax, icm_ay, icm_az);

        printf("ICM_ACC: %.3fg %.3fg %.3fg | ICM_GYRO: %.1f %.1f %.1f | ICM_PITCH=%.1f° ROLL=%.1f°\n",
            icm_ax, icm_ay, icm_az, icm_gx, icm_gy, icm_gz, icm_pitch, icm_roll);

       /*
       * Pour le MPU
       */
      // Conversion accel
        float mpu_ax = mpu6050_accel_to_g(mpu.ax, 16384.0f);
        float mpu_ay = mpu6050_accel_to_g(mpu.ay, 16384.0f);
        float mpu_az = mpu6050_accel_to_g(mpu.az, 16384.0f);

        // Conversion gyro
        float mpu_gx = mpu6050_gyro_to_dps(mpu.gx, 131.0f);
        float mpu_gy = mpu6050_gyro_to_dps(mpu.gy, 131.0f);
        float mpu_gz = mpu6050_gyro_to_dps(mpu.gz, 131.0f);

        // Angles
        float mpu_pitch = compute_pitch(mpu_ax, mpu_ay, mpu_az);
        float mpu_roll  = compute_roll(mpu_ax, mpu_ay, mpu_az);

        printf("MPU_ACC: %.3fg %.3fg %.3fg | MPU_GYRO: %.1f %.1f %.1f | PITCH=%.1f° ROLL=%.1f°\n",
            mpu_ax, mpu_ay, mpu_az, mpu_gx, mpu_gy, mpu_gz, mpu_pitch, mpu_roll);

//        printf("MPU: AX=%6d AY=%6d AZ=%6d | ICM: AX=%6d AY=%6d AZ=%6d\n",
//               mpu_ax, mpu_ay, mpu_az,
//               icm_ax, icm_ay, icm_az);

        usleep(100000);
    }

    return 0;
}
