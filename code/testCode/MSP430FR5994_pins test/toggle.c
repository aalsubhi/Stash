#include <msp430fr5994.h>

void Clocks_config();

int main(void)
{
WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
PM5CTL0 &= ~LOCKLPM5; // Clear the LOCKLPM5 bit in the PM5CTL0 register. It is important to unlock the state of the I/Os and the modules
Clocks_config(); // configure the clocks


    //Time charge pin
    P4DIR |= BIT6;
    P4OUT |= BIT6;
    
//p1 pins
 P7DIR |= BIT1;
 P5DIR |= BIT4;
 P5DIR |= BIT5;
 P5DIR |= BIT6;
 P4DIR |= BIT7;
 P1DIR |= BIT4;
 P5DIR |= BIT2;
 P5DIR |= BIT0;
 P3DIR |= BIT0;
 P4DIR |= BIT3;
 P4DIR |= BIT0;
 P2DIR |= BIT3;

//p2 pins
 P3DIR |= BIT5;
 P1DIR |= BIT6;
 P1DIR |= BIT7;
P2DIR |= BIT2;
P3DIR |= BIT7;
P2DIR |= BIT7;
P4DIR |= BIT2;
P4DIR |= BIT1;
P1DIR |= BIT0;

//p3 Pins
  PJDIR |= BIT1;
 P2DIR |= BIT5;
 P2DIR |= BIT6;
P2DIR |= BIT4;
PJDIR |= BIT2;
P3DIR |= BIT4;
P1DIR |= BIT1;
P1DIR |= BIT2;
P5DIR |= BIT7;


for (;;){

  // p1 pins
    P7OUT ^= BIT1;
    P5OUT ^= BIT4;
    P5OUT ^=BIT5;
    P5OUT ^= BIT6;
    P4OUT ^=BIT7;
    P1OUT ^= BIT4;
    P5OUT ^= BIT2;
    P5OUT ^= BIT0;
    P3OUT ^= BIT0;
    P4OUT ^= BIT3;
    P4OUT ^= BIT0;
    P2OUT ^= BIT3;

//p2 pins
    P3OUT ^= BIT5;
    P1OUT ^= BIT6;
    P1OUT ^= BIT7;
   P2OUT ^= BIT2;
   P3OUT ^=BIT7;
   P2OUT ^=BIT7;
   P4OUT ^= BIT2;
   P4OUT ^= BIT1;
   P1OUT ^= BIT0;

//p3 pins
    PJOUT ^= BIT1;
   P2OUT ^=BIT5;
   P2OUT ^= BIT6;
  P2OUT ^= BIT4;
  PJOUT ^= BIT2;
  P3OUT ^=BIT4;
  P1OUT ^=BIT1;
  P1OUT ^= BIT2;
  P5OUT ^=BIT7;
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


