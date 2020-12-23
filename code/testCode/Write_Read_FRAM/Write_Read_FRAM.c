#include <msp430fr5989.h>
#include <stdint.h>
#define FRAM_WRITE_SIZE 2                   /* Write 2 bytes into FRAM */
//#define FRAM_DEFAULT_VALUE 0              /* Initialize FRAM to 0 */
//#define FRAM_TEST_START   0x10000
uint8_t __attribute__((persistent))  FRAM_buffer1[FRAM_WRITE_SIZE] = {0}; /* Initialize FRAM buffer */
//unsigned long __attribute__((persistent)) FRAM_buffer1[FRAM_WRITE_SIZE] = {0};
//unsigned char *FRAM_write_ptr;

int main(void){
	WDTCTL = WDTPW + WDTHOLD;				//Stop watchdog timer
  PM5CTL0 &= ~LOCKLPM5;						//Free or unlock pins from high Impedance
	//FRAM_write_ptr = (unsigned char *)FRAM_TEST_START;              // Sets start address for FRAM pointer at 0x10000
	//FRAM_buffer1[0] = FRAM_buffer1[1] = 0;  // Clears the values at these three locations in FRAM

	while(1)
	{
  	__delay_cycles(800);
		//Read from FRAM
		//FRCTL0 = FRCTLPW | WPROT_0;       /* Disable global FRAM memory Protection */
		  FRAM_buffer1[0] += 1 ;     /* write to FRAM */
		  FRAM_buffer1[1] += 1;     /* write to FRAM */
		// *FRAM_write_ptr += 1;
		//FRAM_write_ptr[0] += 1 ;     /* write to FRAM */
		//*FRAM_write_ptr += 1;
		//FRAM_write_ptr[1] += 1;     /* write to FRAM */
		//FRCTL0 = FRCTLPW | WPROT_1;       /* Enable global FRAM memory Protection */
		 __no_operation();                   // For debugger
	//	__bis_SR_register(LPM3_bits);
	}

	return 0;
}
