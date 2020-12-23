#include <msp430fr5989.h>
#include <stdint.h>
#include<stdlib.h>
void Clocks_config();
void Ports_config();
int main(void)
{
WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
PM5CTL0 &= ~LOCKLPM5; // Clear the LOCKLPM5 bit in the PM5CTL0 register. It is important to unlock the state of the I/Os and the modules
Clocks_config(); // configure the clocks
Ports_config();

//p1 pins
 P4DIR |= BIT1;
 P4DIR |= BIT2;
 P4DIR |= BIT3;
 P1DIR |= BIT5;
 P2DIR |= BIT4;
 P2DIR |= BIT5;
 P3DIR |= BIT0;
 P3DIR |= BIT1;
 P9DIR |= BIT4;
 P9DIR |= BIT3;
 P9DIR |= BIT0;
 P2DIR |= BIT2;

//p2 pins
 P5DIR |= BIT0;
 P1DIR |= BIT6;
 P1DIR |= BIT7;
P1DIR |= BIT4;
P5DIR |= BIT3;
P2DIR |= BIT7;
P9DIR |= BIT2;
P9DIR |= BIT1;
P1DIR |= BIT0;

//p3 Pins
  PJDIR |= BIT1;
 P3DIR |= BIT4;
 P3DIR |= BIT5;
P3DIR |= BIT6;
PJDIR |= BIT2;
P3DIR |= BIT3;
P1DIR |= BIT1;
P1DIR |= BIT2;
P3DIR |= BIT7;


for (;;){

  // p1 pins
  P4OUT ^= BIT1;
  P4OUT ^= BIT2;
  P4OUT ^= BIT3;
  P1OUT ^= BIT5;
  P2OUT ^= BIT4;
  P2OUT ^= BIT5;
  P3OUT ^= BIT0;
  P3OUT ^= BIT1;
  P9OUT ^= BIT4;
  P9OUT ^= BIT3;
  P9OUT ^= BIT0;
  P2OUT ^= BIT2;

//p2 pins

 P5OUT ^= BIT0;
 P1OUT ^= BIT6;
 P1OUT ^= BIT7;
P1OUT ^= BIT4;
P5OUT ^= BIT3;
P2OUT ^= BIT7;
P9OUT ^= BIT2;
P9OUT ^= BIT1;
P1OUT ^= BIT0;

//p3 pins
PJOUT ^= BIT1;
P3OUT ^= BIT4;
P3OUT ^= BIT5;
P3OUT ^= BIT6;
PJOUT ^= BIT2;
P3OUT ^= BIT3;
P1OUT ^= BIT1;
P1OUT ^= BIT2;
P3OUT ^= BIT7;
//
 //__delay_cycles(1000000); // 100ms delay
 __delay_cycles(100000); // 1ms delay





}
}

void Clocks_config(){
  // configure clocks by using Clock System Control Registers (CSCTLx)
  CSCTL0 = CSKEY; // Unlock clock registers
  CSCTL1 = DCOFSEL_6;                       //DCOFSEL_6=  Set DCO to 8MHz , DCOFSEL_0 = Set DCO to 1MHz, DCOFSEL_3 = Set DCO to 4MHz
  CSCTL2 = SELA__VLOCLK | SELS__DCOCLK | SELM__DCOCLK; // SELA__VLOCLK = ACLK Source Select VLOCLK (10-kHz typical frequency),SMCLK = MCLK = DCO (1MHz)
  CSCTL3 = DIVA__8 | DIVS__1 | DIVM__1;     // DIVA_8 = ACLK Source Divider f(ACLK)/8 = 10kHz/8 = 1.25kHz/s = 1250 Hz/s, DIVS__1= set SMCLK divider to 1 ,  DIVM__1= set MCLK divider to1
  CSCTL4 &= ~VLOOFF; // 0b = VLO(Internal Very-Low-Power Low-Frequency Oscillator) is on // VLO=10-kHz
  CSCTL0_H = 0x00;  // Lock clock registers// Write access is disabled by writing an incorrect password in byte mode to the CSCTL0 upper byte (CSCTL0_H).
}


void Ports_config(){

  // setting unused  ports as input with pull down resistors
  //1- PXDIR = 0

  // 2- PXOUT = 0 pull down enable, PXOUT = 0 pull up enable
   //3- PxREN = 0
  // PXREN set to zero to disable pull up/down resistor
  //
  P1DIR = 0b00000000; // 1- set p1 to input (0)
  P1OUT = 0b00000000; // 2- pull down enable = 0, pull up = 1
  P1REN = 0b11111111; // 3- enable pullup/down =1 , disable pullup/down = 0

  P2DIR = 0b00000000;
  P2OUT = 0b00000000;
  P2REN = 0b01111111;

  P3DIR = 0b00000000;
  P3OUT = 0b00000000;
  P3REN = 0b10000111;

  P4DIR = 0b00000000;
  P4OUT = 0b00000000;
  P4REN = 0b11111111;

  P5DIR = 0b00000000;
  P5OUT = 0b00000000;
  P5REN = 0b11111110;

  P9DIR = 0b00000000;
  P9OUT = 0b00000000;
  P9REN = 0b11111101;

  PJDIR = 0b00000000;
  PJOUT = 0b00000000;
  PJREN = 0b11111001;

}
