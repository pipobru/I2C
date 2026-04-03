#include <math.h>
#include <stdint.h>


float icm_accel_to_g(int16_t raw);
float icm_gyro_to_dps(int16_t raw);
float rad_to_deg(float rad);
float compute_pitch(float ax, float ay, float az);
float compute_roll(float ax, float ay, float az);