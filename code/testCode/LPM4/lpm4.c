#include <msp430fr5989.h>
#include <stdint.h>
#include<stdlib.h>

//void Ports_config();
int main(void)
{
WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
PM5CTL0 &= ~LOCKLPM5; // Clear the LOCKLPM5 bit in the PM5CTL0 register. It is important to unlock the state of the I/Os and the modules
// setting all ports as input with pull down resistors

P1DIR = 0; // 1- set p1 to input (0)
P1REN = 0b11110111; // 2- enable pull up/down resistors for all 7 bits of p1
P1OUT = 0b00001000; // 3- pull down enable (0)

P2DIR = 0b00000001;
P2REN = 0b11111110;
P2OUT = 0;

P3DIR = 0;
P3REN = 0xFF;
P3OUT = 0;

P4DIR = 0;
P4REN = 0b00001111;
P4OUT = 0b11110000;

P5DIR = 0;
P5REN = 0b00001111;
P5OUT = 0b11110000;

P9DIR = 0;
P9REN = 0xFF;
P9OUT = 0;

PJDIR = 0;
PJREN = 0xFF;
PJOUT = 0;

// configure ACLK by using Clock System Control Registers (CSCTLx)
CSCTL0 = CSKEY; // Unlock clock registers
CSCTL2 |= SELA__VLOCLK; // ACLK Source Select VLOCLK (10-kHz typical frequency)
CSCTL3 |= DIVA__8; // ACLK Source Divider f(ACLK)/8 = 10kHz/8 = 1.25kHz/s = 1250 Hz/s
CSCTL4 &= ~VLOOFF; // 0b = VLO(Internal Very-Low-Power Low-Frequency Oscillator) is on // VLO=10-kHz
CSCTL0_H = 0x00;  // Lock clock registers// Write access is disabled by writing an incorrect password in byte mode to the CSCTL0 upper byte (CSCTL0_H).


for (;;){

__bis_SR_register(LPM4_bits );

}




}
