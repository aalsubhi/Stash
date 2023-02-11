#include <msp430fr5989.h>
#include <stdint.h>
#include<stdlib.h>
void Clocks_config();
void Ports_config();
void TimerA_config();

volatile uint16_t __attribute__((section(".persistent"))) T_Counter =0;
volatile uint8_t __attribute__((section(".persistent"))) flag =0;
//time keeper pin p1.3 , p2.0
int main(void)
{
WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
PM5CTL0 &= ~LOCKLPM5; // Clear the LOCKLPM5 bit in the PM5CTL0 register. It is important to unlock the state of the I/Os and the modules
    Ports_config();
    Clocks_config(); // configure the clocks
    TimerA_config();
    // configure P2.5 as port interrupt
//    P2DIR &= ~BIT5; // P2.5 as input
//    P2IES  &= ~ BIT5;                  // P2IES-> Port 2 Interrupt Edge Select Register , lo/Hi edge
//    P2IFG &= ~BIT5;                   // cleared P3IFG-> Port 2 Interrupt Flag Register
//    P2IE |= BIT5;                    //P2IE-> Port 2 Interrupt Enable Register,  P2.5 interrupt enabled
//p1 pins
// P4DIR |= BIT1;
// P4DIR |= BIT2;
// P4DIR |= BIT3;
// P1DIR |= BIT5;
// P2DIR |= BIT4;
// P2DIR |= BIT5;
// P3DIR |= BIT0;
// P3DIR |= BIT1;
// P9DIR |= BIT4;
// P9DIR |= BIT3;
// P9DIR |= BIT0;
// P2DIR |= BIT2;

//p2 pins
// P5DIR |= BIT0;
// P1DIR |= BIT6;
// P1DIR |= BIT7;
//P1DIR |= BIT4;
//P5DIR |= BIT3;
//P2DIR |= BIT7;
//P9DIR |= BIT2;
//P9DIR |= BIT1;
//P1DIR |= BIT0;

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
//  P4OUT ^= BIT1;
//  P4OUT ^= BIT2;
//  P4OUT ^= BIT3;
//  P1OUT ^= BIT5;
//  P2OUT ^= BIT4;
//  P2OUT ^= BIT5;
//  P3OUT ^= BIT0;
//  P3OUT ^= BIT1;
//  P9OUT ^= BIT4;
//  P9OUT ^= BIT3;
//  P9OUT ^= BIT0;
//  P2OUT ^= BIT2;

//p2 pins

// P5OUT ^= BIT0;
// P1OUT ^= BIT6;
// P1OUT ^= BIT7;
//P1OUT ^= BIT4;
//P5OUT ^= BIT3;
//P2OUT ^= BIT7;
//P9OUT ^= BIT2;
//P9OUT ^= BIT1;
//P1OUT ^= BIT0;

//p3 pins

//P3OUT ^= BIT4;
//P3OUT ^= BIT5;
//P3OUT ^= BIT6;
//PJOUT ^= BIT2;
//P3OUT ^= BIT3;
//P1OUT ^= BIT1;
//P1OUT ^= BIT2;
//P3OUT ^= BIT7;
//
 //__delay_cycles(1000000); // 100ms delay
// __delay_cycles(100000); // 1ms delay


    __bis_SR_register(LPM3_bits | GIE); // Enter LPM3 w/ interrupts
//    __bis_SR_register(LPM4_bits | GIE); // Enter LPM3 w/ interrupts

    PJOUT |= BIT1;
    P3OUT &= ~BIT4;
//    PJOUT ^= BIT1; // chrage c1 cap
//
//    if (!(PJOUT & BIT1)) //check if the c1 is no longer is needed to be charged
//    {
//    P3OUT |= BIT4;
//    __delay_cycles(100); //  100 = 100 us delay min to discharge the persist cap
//    P3OUT &= ~BIT4;
//    }
   

}
}

void Clocks_config()
{
    // configure clocks by using Clock System Control Registers (CSCTLx)
    CSCTL0 = CSKEY; // Unlock clock registers
    CSCTL1 = DCOFSEL_0;                       //DCOFSEL_6=  Set DCO to 8MHz , DCOFSEL_0 = Set DCO to 1MHz, DCOFSEL_3 = Set DCO to 4MHz
    CSCTL2 = SELA__VLOCLK | SELS__DCOCLK | SELM__DCOCLK; // SELA__VLOCLK = ACLK Source Select VLOCLK (10-kHz typical frequency),SMCLK = MCLK = DCO (1MHz)
    CSCTL3 = DIVA__8 | DIVS__1 | DIVM__1;     // DIVA_8 = ACLK Source Divider f(ACLK)/8 = 10kHz/8 = 1.25kHz/s = 1250 Hz/s, DIVS__1= set SMCLK divider to 1 ,  DIVM__1= set MCLK divider to1
    CSCTL4 &= ~VLOOFF; // 0b = VLO(Internal Very-Low-Power Low-Frequency Oscillator) is on // VLO=10-kHz
    CSCTL0_H = 0x00;  // Lock clock registers// Write access is disabled by writing an incorrect password in byte mode to the CSCTL0 upper byte (CSCTL0_H).
}

void TimerA_config()
{

    // Configure TimerA0 and its interrupt
    TA0R = 0;        // reset the counter
    TA0CTL = TASSEL_1 + MC__UP + ID__2; //TA0CTL-> Timer A0 Control Registers, TASSEL_1-> Timer A clock source select 1 =ACLK, MC__UP-> Timer counts up to the value in  TAxCCR0 and count down to 0,
    //  ID__2 -> clock divider by 2, 1250 Hz/2= 625 Hz/s
    TA0CCR0 = 292; //  0.5s, TA0CCR0 (Timer A0 Capture Compare Register 0)-> 16-bit counter should not exced 65536 = 2^16 , since the clock is 625 Hz/s and the timer count mode is up 625 gives 1 seconds
    // note that VLOCLK is not Very accurate. you can test that by toggling a pin in the loop and use the scope to watch that pin to know the exact time for the timer
    TA0CCTL0 = CCIE;          //set TA0CCTL0->Timer_A0 Capture/Compare Control 0 Register to CCIE-> Capture/compare interrupt enable
    TA0CTL |=TAIE; // TAIE-> Timer_A interrupt enable. This bit enables the TAIFG interrupt request, 0b = Interrupt disabled, 1b = Interrupt enabled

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
  P1REN = 0b11110111; // 3- enable pullup/down =1 , disable pullup/down = 0

  P2DIR = 0b00000000;
  P2OUT = 0b00000000;
  P2REN = 0b11111110;

  P3DIR = 0b00000000;
  P3OUT = 0b00000000;
  P3REN = 0b11111111;

  P4DIR = 0b00000000;
  P4OUT = 0b00000000;
  P4REN = 0b11111111;

  P5DIR = 0b00000000;
  P5OUT = 0b00000000;
  P5REN = 0b11111111;

  P9DIR = 0b00000000;
  P9OUT = 0b00000000;
  P9REN = 0b11111111;

  PJDIR = 0b00000000;
  PJOUT = 0b00000000;
  PJREN = 0b11111101;

}

//Interrupt service routine for Timer_A0 to wake up from LPM3
void __attribute__ ((interrupt(TIMER0_A0_VECTOR))) Timer_A(void)
{
    TA0CTL |= TACLR; // TACLR-> to clear TAR(Timer A Register), the clock divider logic (the divider setting remains unchanged), and the count direction
    TA0CTL &= ~TAIFG; // TAIFG-> Timer_A interrupt flag, 0b = No interrupt pending

    T_Counter +=1;
    
 
    if(T_Counter>=50)
    {
        T_Counter = 0;
        __bic_SR_register_on_exit(LPM3_bits | GIE); //  Exit LPM3 and clear Globle interrupt
    }

}
//void __attribute__ ((interrupt(PORT2_VECTOR))) Port_1(void)
//{
//    P2IFG &=~BIT5;                        // P2.5 IFG cleared
//    __bic_SR_register_on_exit(LPM4_bits| GIE);
//
//
//}
