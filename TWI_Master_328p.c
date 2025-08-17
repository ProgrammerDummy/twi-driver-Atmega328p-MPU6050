#include <avr/io.h> //should automatically include <avr/iom328p.h>
#include <avr/interrupt.h>
#include <util/twi.h>
#include <stdint.h>

#include "TWI_Master_328p.h"

//DEBUGwire fuse must be disabled 

static volatile unsigned char TWI_buffer[TWI_BUFFER_SIZE];
static volatile unsigned char TWI_message_size;  
static volatile unsigned char TWI_state = TW_NO_INFO; //this effectively holds TWSR information --> a dummy variable 

static uint8_t set_SCL_parameters(const uint8_t scl_frequency, volatile uint8_t * const twsr) {
    *twsr &= ~((1 << TWPS1) | (1 << TWPS0));
    uint16_t hypothetical_twbr;
    uint16_t prescalar = 1; //1, 4, 16, 64

    for(size_t i = 0; i < 4; i++) {
        hypothetical_twbr = ((F_CPU/scl_frequency)-16)/(2*prescalar);
        if(hypothetical_twbr < 256) {
            *twsr += i;
            TWBR = hypothetical_twbr;
            return 1;
        }
        prescalar = prescalar << 2;
    }
}

unsigned char TWI_Transceiver_busy(void) { //is the TWI system actively managing a data transaction?

    return TWCR & (1 << TWIE); //check the TWI interrupt enable bit in the control register to see if transceiver is occupied with ISR

    //why are we only checking TWIE? we are not checking SREG I-bit because those are global interrupts, not mutually exclusive to the TWI interrupts, so it might be disabled
    //we are not checking the TWINT of TWCR because it is set by hardware after an operation is completed, setting SCL low until confirming that TWIE & SREG I-bit are enabled --> ISR fired

    /*
    when busy, the ISR is controlling the data bus, SCL/SDA lines are actively driven, a data transaction is ongoing 
    hardware is sending/receiving bytes step by step: MT: [START] --> SLA + R/W --> data bytes --> ACK/NACK? --> SR:[STOP]

    DO NOT start new transactions or access TWI buffer
    */
}

void TWI_Master_init(void) {
    //set up TWI master to intial standby state
    //enable TWINT (TWI interrupt flag) after initialization 

    DDRC &= ~((1 << PORTC4) | (1 << PORTC5));

    PORTC |= (1 << PORTC4) | (1 << PORTC5);

    set_SCL_parameters();

    TWBR = TWI_TWBR; //TWBR defined as _SFR_MEM8(0xB8), mem. address at 0xB8 --> NEED TO REDEFINE AFTER LOOKING AT FUSES ALSO REDEFINE IN TWI_Master_328p.h!!!!!

    TWSR &= ~((1 << TWPS1) | (1 << TWPS0));

    TWDR = 0xFF; //resetting the data and address shift reg.

    TWCR = (0 << TWINT) | (0 << TWEA) | (0 << TWSTA) | (0 << TWSTO) | (0 << TWWC) | (1 << TWEN) | (0 << TWIE); //remember to enable interrupts from main application after initializing TWI
    
    //need to activate internal pullups for TWI for SCL and SDA 
}

void TWI_Master_start_transceiver_with_data(unsigned char *message, unsigned char message_size) {
    //call this function to send a prepared message 
    //first byte contains SLA+R/W
    //consecutive bytes contain data to be sent or empty locations for data to be written, including the number of bytes to be sent/read as well as the address byte
    //this function will pass control to the TWI_ISR, and wait until TWI_ISR is finished, then initialize next operation and end (return)

    while(TWI_Transceiver_busy()); //letting the TWI_transceiver finish

    unsigned char dummy;

    TWI_message_size = message_size; //how many bytes to send/receive from slave

    TWI_buffer[0] = message[0]; //first byte contains SLA + R/W --> copying memory address byte

    if(!(message[0] & 1)) { //checking for Write bit
        for(dummy = 1; dummy < message_size; dummy++) {
            TWI_buffer[dummy] = message[dummy]; //copying the data to buffer
        }
    }

    TWI_transmission_succeed = 0; //clearing the transmission succeed bit before starting a new one

    TWI_state = TW_NO_INFO; //reset value for TWSR --> resetting the state machine, TWINT = 0.

    TWCR = (1 << TWINT) | (0 << TWEA) | (1 << TWSTA) | (0 << TWSTO) | (0 << TWWC) | (1 << TWEN) | (1 << TWIE); //start condition, any "dont-cares" are set to 0

}

void TWI_Master_start_transceiver(void) {
    //this function resends the last message --> just access the buffer
    //also passes control to the TWI_ISR, and wait until TWI_ISR is finished, then initialize next operation and end (return)

    while(TWI_Transceiver_busy());

    TWI_transmission_succeed = 0; 

    TWI_state = TW_NO_INFO;

    TWCR = (1 << TWINT) | (0 << TWEA) | (1 << TWSTA) | (0 << TWSTO) | (0 << TWWC) | (1 << TWEN) | (1 << TWIE);

}

unsigned char TWI_Master_get_state_info() {
    //fetch state information of the previous operation

    while(TWI_Transceiver_busy());

    return TWI_state; 
}

unsigned char TWI_Master_get_data_from_transceiver(unsigned char *message, unsigned char message_size) {

    while(TWI_Transceiver_busy());

    if(TWI_transmission_succeed) {
        for(unsigned char dummy = 1; dummy < message_size; dummy++) {
            message[dummy] = TWI_buffer[dummy];
        }
    }

    return TWI_transmission_succeed;

}

ISR(TWI_vect) { //__vector_24 

    static unsigned char TWI_bufferPointer;

    switch(TWSR & 0xF8) { //following the ISR interrupt service 
        case TW_START: //START has been transmitted
        case TW_REP_START: //REPEATED START
            TWI_bufferPointer = 0;

        case TW_MT_SLA_ACK: //SLA + W transmitted, ACK received
        case TW_MT_DATA_ACK: //data transmitted, ACK received
            if(TWI_bufferPointer >= TWI_message_size) { //is transaction finished? all bytes sent? buffer pointer at end? --> YES
                TWI_transmission_succeed = 1; //transaction succeeded
                TWCR = (1 << TWINT) | (0 << TWEA) | (0 << TWSTA) | (1 << TWSTO) | (0 << TWWC) | (1 << TWEN) | (0 << TWIE);
                //disable interrupt, send STOP condition, TWI still enabled
                break;
            }
            //more data bytes to send? --> YES
            TWDR = TWI_buffer[TWI_bufferPointer++]; //load next byte and increment buffer index by 1
            TWCR = (1 << TWINT) | (0 << TWEA) | (0 << TWSTA) | (0 << TWSTO) | (0 << TWWC) | (1 << TWEN) | (1 << TWIE); //interrupts are still enabled (continue)
            break;
        
        case TW_MR_DATA_ACK: //if a data byte has been received and ACK transmitted
            TWI_buffer[TWI_bufferPointer++] = TWDR;
        case TW_MR_SLA_ACK: //if STA + R has been transmitted and ACK received
            if(TWI_bufferPointer == TWI_message_size-1) { //is this the last byte to receive?
                //YES
                TWCR = (1 << TWINT) | (0 << TWEA) | (0 << TWSTA) | (0 << TWSTO) | (0 << TWWC) | (1 << TWEN) | (1 << TWIE); //initalize NACK and keep interrupts on
                break;
            }
            
            //NO, more to receive!
            TWCR = (1 << TWINT) | (1 << TWEA) | (0 << TWSTA) | (0 << TWSTO) | (0 << TWWC) | (1 << TWEN) | (1 << TWIE); //initialize ACK and keep interrupts on
            break;
        
        case TW_MR_DATA_NACK: //if data byte received successfully and NACK transmitted --> final byte and transaction completed properly
            TWI_buffer[TWI_bufferPointer] = TWDR; //store the final received byte
            TWI_transmission_succeed = 1;
            TWCR = (1 << TWINT) | (0 << TWEA) | (0 << TWSTA) | (1 << TWSTO) | (0 << TWWC) | (1 << TWEN) | (0 << TWIE); //initialize stop conditon and clear interrupt flag
            break;

        case TW_MR_ARB_LOST: //from here the error states begin, arbitration lost, retry to gain master control
            TWCR = (1 << TWINT) | (0 << TWEA) | (1 << TWSTA) | (0 << TWSTO) | (0 << TWWC) | (1 << TWEN) | (1 << TWIE); //RESTARTs and also enables interrupt flag while clearing TWI_interrupt
            break;

        case TW_MR_SLA_NACK: //if SLA + R transmitted and NACK received
        case TW_MT_SLA_NACK: //if SLA + W transmitted and NACK received
        case TW_MT_DATA_NACK: //if data transmitted and NACK received
        case TW_BUS_ERROR: //if bus error due to illegal start/stop condition
        default: 
            TWI_state = TWSR; //storing TWI state information
            TWCR = (0 << TWINT) | (0 << TWEA) | (0 << TWSTA) | (0 << TWSTO) | (0 << TWWC) | (1 << TWEN) | (0 << TWIE);
            break;
    }
}

