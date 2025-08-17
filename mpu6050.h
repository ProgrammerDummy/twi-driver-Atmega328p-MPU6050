#include <stdint.h>

static uint8_t set_parameters(const uint8_t scl_frequency, uint8_t * const twbr, uint8_t const twsr);

void mpu6050_init();

unsigned char mpu6050_begin();

float mpu6050_get_gyro_X();

float mpu6050_get_gyro_Y();

float mpu6050_get_gyro_Z();

float mpu6050_get_accel_X();

float mpu6050_get_accel_Y();

float mpu6050_get_accel_Z();


