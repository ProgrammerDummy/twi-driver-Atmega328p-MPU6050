
#define TWI_TWBR 0x20 //assuming we are using 8 Mhz (internal RC oscillator) and using standard i2c speed of 100 kHz, then TWBR is 32, prescalar also set to 00.
#include <stdint.h>

#define ENABLE 1
#define DISABLE 0

#define TWI_BUFFER_SIZE 16 

unsigned volatile char TWI_transmission_succeed; //this is NOT TWSR, but rather to discern whether transmission worked. Only 1 bit will be used to determine whether the transmission worked



unsigned char TWI_Transceiver_busy(void);
void TWI_Master_init(void);
void TWI_Master_start_transceiver_with_data(unsigned char *message, unsigned char message_size);
void TWI_Master_start_transceiver(void);
unsigned char TWI_Master_get_state_info();
unsigned char TWI_Master_get_data_from_transceiver(unsigned char *message, unsigned char message_size);
