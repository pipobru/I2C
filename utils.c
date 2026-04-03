#include "utils.h"


float icm_accel_to_g(int16_t raw)
{
    // ±4g => 8192 LSB/g
    return (float)raw / 8192.0f;
}
float icm_gyro_to_dps(int16_t raw)
{
    // ±1000 dps => 32.8 LSB/(°/s)
    return (float)raw / 32.8f;
}


float rad_to_deg(float rad)
{
    return rad * (180.0f / M_PI);
}

float compute_pitch(float ax, float ay, float az)
{
    return rad_to_deg(atan2f(ax, sqrtf(ay*ay + az*az)));
}

float compute_roll(float ax, float ay, float az)
{
    return rad_to_deg(atan2f(ay, sqrtf(ax*ax + az*az)));
}
