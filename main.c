#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/twi.h>
#include <stdint.h>

#include "TWI_Master_328p.h"
#include "mpu6050.h"

#define F_CPU 16000000UL

int main() {

    unsigned char TWI_targetSLA;
    unsigned char temp;
    unsigned char TWI_operation = 0;

    TWI_Master_init();
    
    //enabling global interrupts
    sei(); 

    //initalizing mpu6050 config settings
    mpu6050_init(); 

    //if mpu6050_begin() doesn't fail --> check pass!
    if(mpu6050_begin()) { 
        //superloop begins
        for(;;) { 

            float sigma1 = mpu6050_get_gyro_X();
            float sigma2 = mpu6050_get_gyro_Y();
            float sigma3 = mpu6050_get_gyro_Z();

            float sigma4 = mpu6050_get_accel_X();
            float sigma5 = mpu6050_get_accel_Y();
            float sigma6 = mpu6050_get_accel_Z();

            unsigned char sigma0;
            sigma0 = 0;
            
        }
    }

}
