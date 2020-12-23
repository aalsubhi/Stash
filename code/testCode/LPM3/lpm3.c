#include <msp430fr5989.h>
#include <stdint.h>
#include<stdlib.h>

//void Ports_config();
int main(void)
{
WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
PM5CTL0 &= ~LOCKLPM5; // Clear the LOCKLPM5 bit in the PM5CTL0 register. It is important to unlock the state of the I/Os and the modules
// setting all ports as input with pull down resistors

// setting unused  ports as input with pull down resistors
//1- PXDIR = 0
//2- PxREN = 0
// PXOUT = 0 pull down enable, PXOUT = 0 pull up enable

// PXREN set to zero to disable pull up/down resistor

P1DIR = 0b00000000; // 1- set p1 to input (0)
P1REN = 0b11111111; // 2- enable pull =1 , disable = 0
P1OUT = 0b00000000; // 3- pull down enable = 0, pull up = 1

P2DIR = 0b00000000;
P2REN = 0b01111111;
P2OUT = 0b00000000;

P3DIR = 0b00000000;
P3REN = 0b10000111;
P3OUT = 0b00000000;

P4DIR = 0b00000000;
P4REN = 0b11111111;
P4OUT = 0b00000000;

P5DIR = 0b00000000;
P5REN = 0b11111110;
P5OUT = 0b00000000;

P9DIR = 0b00000000;
P9REN = 0b11111101;
P9OUT = 0b00000000;

PJDIR = 0b00000000;
PJREN = 0b11111001;
PJOUT = 0b00000000;


/*
P1DIR = 0b00000000; // 1- set p1 to input (0)
P1REN = 0b11111111; // 2- enable pull =1 , disable = 0
P1OUT = 0b00000000; // 3- pull down enable = 0, pull up = 1

P2DIR = 0b00000000;
P2REN = 0b11111111;
P2OUT = 0b00000000;

P3DIR = 0b00000000;
P3REN = 0b11111111;
P3OUT = 0b00000000;

P4DIR = 0b00000000;
P4REN = 0b11111111;
P4OUT = 0b00000000;

P5DIR = 0b00000000;
P5REN = 0b11111111;
P5OUT = 0b00000000;

P9DIR = 0b00000000;
P9REN = 0b11111111;
P9OUT = 0b00000000;

PJDIR = 0b00000000;
PJREN = 0b11111111;
PJOUT = 0b00000000;
*/
  // configure ACLK by using Clock System Control Registers (CSCTLx)
  CSCTL0 = CSKEY; // Unlock clock registers
  CSCTL2 |= SELA__VLOCLK; // ACLK Source Select VLOCLK (10-kHz typical frequency)
  CSCTL3 |= DIVA__8; // ACLK Source Divider f(ACLK)/8 = 10kHz/8 = 1.25kHz/s = 1250 Hz/s
  CSCTL4 &= ~VLOOFF; // 0b = VLO(Internal Very-Low-Power Low-Frequency Oscillator) is on // VLO=10-kHz
  CSCTL0_H = 0x00;  // Lock clock registers// Write access is disabled by writing an incorrect password in byte mode to the CSCTL0 upper byte (CSCTL0_H).

for (;;){
__bis_SR_register(LPM3_bits );
}




}
