#include <util/twi.h>
#include <stdint.h>
#include "mpu6050.h"
#include "TWI_Master_328p.h"
#include "mpu6050_registers.h"

void mpu6050_init() { //configures necessary settings of mpu6050: exit sleep mode, low-pass filter bandwidth, 

    unsigned char tempBuffer[3]; 

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 0; //SLA + W
    tempBuffer[1] = MPU6050_RA_PWR_MGMT_1; //PWR_MGMT_1 register address
    tempBuffer[2] = 0x00; //sets PWR_MGMT_1 reg to all 0, makes clock source an internal 8Mhz oscillator

    while(TWI_Transceiver_busy());

    TWI_Master_start_transceiver_with_data(tempBuffer, 3); 

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 0;
    tempBuffer[1] = MPU6050_RA_CONFIG;
    tempBuffer[2] = 0x01;

    while(TWI_Transceiver_busy());

    TWI_Master_start_transceiver_with_data(tempBuffer, 3);

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 0;
    tempBuffer[1] = MPU6050_RA_GYRO_CONFIG;
    tempBuffer[2] = 0x10;

    while(TWI_Transceiver_busy());

    TWI_Master_start_transceiver_with_data(tempBuffer, 3);

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 0;
    tempBuffer[1] = MPU6050_RA_ACCEL_CONFIG;
    tempBuffer[2] = 0x00;

    while(TWI_Transceiver_busy());

    TWI_Master_start_transceiver_with_data(tempBuffer, 3);

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 0;
    tempBuffer[1] = MPU6050_RA_SIGNAL_PATH_RESET;
    tempBuffer[2] = 0x00;

    while(TWI_Transceiver_busy());

    TWI_Master_start_transceiver_with_data(tempBuffer, 3);

}

unsigned char mpu6050_begin() { //if failed return 0, if succeeded return the MPU6050 I2C address

    unsigned char tempBuffer[3];

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 0;
    tempBuffer[1] = MPU6050_RA_WHO_AM_I; 

    //sending write request, now internal pointer -> WHO_AM_I register
    TWI_Master_start_transceiver_with_data(tempBuffer, 2); 

    while(TWI_Transceiver_busy());

    if(!TWI_transmission_succeed) {
        return 0;
    }

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 1;

    //repeated start but with read bit
    TWI_Master_start_transceiver_with_data(tempBuffer, 2); 

    while(TWI_Transceiver_busy());

    //retrieving data from mpu6050 regarding its identity
    if(TWI_Master_get_data_from_transceiver(tempBuffer, 2) && tempBuffer[1] == MPU6050_ADDRESS) {
        return 1;
    }

    return 0;

}

float mpu6050_get_gyro_X() { 

    unsigned char tempBuffer[3];

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 0;
    tempBuffer[1] = MPU6050_RA_GYRO_XOUT_H;
    
    TWI_Master_start_transceiver_with_data(tempBuffer, 2);

    while (TWI_Transceiver_busy());

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 1;
    
    TWI_Master_start_transceiver_with_data(tempBuffer, 3);

    while(TWI_Transceiver_busy());

    if(TWI_Master_get_data_from_transceiver(tempBuffer, 3)) {
        int16_t gyro_X_raw = tempBuffer[1];
        gyro_X_raw = gyro_X_raw << 8;
        gyro_X_raw |= tempBuffer[2];
    
        return gyro_X_raw/131.0;
    }

    return 0;
}

float mpu6050_get_gyro_Y() { 

    unsigned char tempBuffer[3];

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 0;
    tempBuffer[1] = MPU6050_RA_GYRO_YOUT_H;
    
    TWI_Master_start_transceiver_with_data(tempBuffer, 2);

    while (TWI_Transceiver_busy());

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 1;
    
    TWI_Master_start_transceiver_with_data(tempBuffer, 3);

    while(TWI_Transceiver_busy());

    if(TWI_Master_get_data_from_transceiver(tempBuffer, 3)) {
        int16_t gyro_Y_raw = tempBuffer[1];
        gyro_Y_raw = gyro_Y_raw << 8;
        gyro_Y_raw |= tempBuffer[2];
        
        return gyro_Y_raw/131.0;
    }

    return 0;
}

float mpu6050_get_gyro_Z() { 

    unsigned char tempBuffer[3];

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 0;
    tempBuffer[1] = MPU6050_RA_GYRO_ZOUT_H;
    
    TWI_Master_start_transceiver_with_data(tempBuffer, 2);

    while (TWI_Transceiver_busy());

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 1;
    
    TWI_Master_start_transceiver_with_data(tempBuffer, 3);

    while(TWI_Transceiver_busy());

    if(TWI_Master_get_data_from_transceiver(tempBuffer, 3)) {
        int16_t gyro_Z_raw = tempBuffer[1];
        gyro_Z_raw = gyro_Z_raw << 8;
        gyro_Z_raw |= tempBuffer[2];

        return gyro_Z_raw/131.0;
    }

    return 0;
}

float mpu6050_get_accel_X() {
    unsigned char tempBuffer[3];

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 0;
    tempBuffer[1] = MPU6050_RA_ACCEL_XOUT_H;
    
    TWI_Master_start_transceiver_with_data(tempBuffer, 2);

    while (TWI_Transceiver_busy());

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 1;
    
    TWI_Master_start_transceiver_with_data(tempBuffer, 3);

    while(TWI_Transceiver_busy());

    if(TWI_Master_get_data_from_transceiver(tempBuffer, 3)) {
        int16_t accel_X_raw = tempBuffer[1];
        accel_X_raw = accel_X_raw << 8;
        accel_X_raw |= tempBuffer[2];

        return accel_X_raw/131.0;
    }

    return 0;
}

float mpu6050_get_accel_Y() {
    unsigned char tempBuffer[3];

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 0;
    tempBuffer[1] = MPU6050_RA_ACCEL_YOUT_H;
    
    TWI_Master_start_transceiver_with_data(tempBuffer, 2);

    while (TWI_Transceiver_busy());

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 1;
    
    TWI_Master_start_transceiver_with_data(tempBuffer, 3);

    while(TWI_Transceiver_busy());

    if(TWI_Master_get_data_from_transceiver(tempBuffer, 3)) {
        int16_t accel_Y_raw = tempBuffer[1];
        accel_Y_raw = accel_Y_raw << 8;
        accel_Y_raw |= tempBuffer[2];

        return accel_Y_raw/131.0;
    }

    return 0;
}

float mpu6050_get_accel_Z() {
    unsigned char tempBuffer[3];

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 0;
    tempBuffer[1] = MPU6050_RA_ACCEL_ZOUT_H;
    
    TWI_Master_start_transceiver_with_data(tempBuffer, 2);

    while (TWI_Transceiver_busy());

    tempBuffer[0] = (MPU6050_ADDRESS << 1) | 1;
    
    TWI_Master_start_transceiver_with_data(tempBuffer, 3);

    while(TWI_Transceiver_busy());

    if(TWI_Master_get_data_from_transceiver(tempBuffer, 3)) {
        int16_t accel_Z_raw = tempBuffer[1];
        accel_Z_raw = accel_Z_raw << 8;
        accel_Z_raw |= tempBuffer[2];

        return accel_Z_raw/131.0;
    }

    return 0;
}  



/*

unsigned volatile char dataBuffer[4] --> array of bytes w data to either send or receive from driver depending on R/W

dataBuffer[0] = (SLA << 1) | (R/W bit)
dataBuffer[1] = register_address (for writes)
dataBuffer[2] = data (for writes)

*/