
/* This App is written to evaluate the slush Cap project in term of event detection.
This App for sensing light level every ~6 seconds  using TimerA1.
If the  is , the notification will be send through radio.
This App runs on msp430fr5989 at 8MHz .
This code is written by Arwa Alsubhi, Novmber, 2019.
*/


#include <msp430fr5989.h>
#include <stdint.h>
#include "../../../radio_lib/cc1101.h"

#define TX_BUFFER_SIZE 18
void Ports_config();
void PortsINT_config();
void TimerA1_config();
void ADC_Pins_config();
void ADC_config();
void Radio_Pins_config();
void Clocks_config();


uint8_t TX_buffer[TX_BUFFER_SIZE] = {5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5};
uint8_t i=0;
uint16_t ADC_value=0;

int main(void)
{
WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
PM5CTL0 &= ~LOCKLPM5;
Ports_config(); //  setting all ports as input with pull down resistors
Clocks_config();
TimerA1_config();
//ADC_config();

//PJDIR |= BIT1; // set Radio Gate(PJ.1) as output
P5DIR |= BIT0; // set tempreture Gate P5.0 as output

 for(;;)
 {
     __bis_SR_register(LPM3_bits | GIE); // Enter LPM3 w/ interrupts

   //  if (P2IN & BIT7) // if the tempreture sensor capacitor is charged
   // {
   //    ADC_Pins_config();
   //   //turn on the tempreture sensor by driving the gate high
   //    P5OUT |=BIT0;
   //   __delay_cycles(1000); // wait 1ms
   //   // Enable and start a single conversion
   //    ADC12CTL0 |= ADC12SC| ADC12ENC;
   //   _bis_SR_register(LPM0_bits | GIE); // LPM0, ADC12_ISR will force exit
   //    ADC_value = ADC12MEM0; // Save MEM0
   //    P5OUT &= ~BIT0; // turn off the tempreture sensor by driving the gate low
   //    ADC12CTL0 &= ~ADC12ENC;                  //disable ADC conversion
   //    P9DIR &= ~BIT1;                          // set up ADC pin P9.1 as input

     //  if (ADC_value < 4000) // check if the light_Level reading is less than 4000
     // {
     //converting tempreture from 32 bits variable to array of 8 bits to send it through radio


 // if (P3IN & BIT3) // if the radio capacitor is fully charged
   if (P2IN & BIT7)
   {
      //turn on the radio by driving the gate high
       //PJOUT |=BIT1;
       P5OUT |=BIT0;
     __delay_cycles(1);
       //Radio startup
      Init();
     SetDataRate(4); // Needs to be the same in Tx and Rx
     SetLogicalChannel(10); //  0Needs to be the same in Tx and Rx
     SetTxPower(4); //4 where 0 is the maximum and 7 is the minimum
	   SendData(TX_buffer, TX_BUFFER_SIZE);

     //turn off the radio by driving the gate low
	   //PJOUT &= ~BIT1;
     P5OUT &= ~BIT0;
    // configure all SPI pins of thr Radio as input to save power
    //
		//__delay_cycles(100);
		Radio_Pins_config();

    }//end RadioCap status pin if


//}//end tempreture sensor capacitor status pin if
  }//end for loop
}//end main
////////////////////////////////////////////////////////////////////
 void Ports_config(){

   // setting unused  ports as input with pull down resistors
   //1- PXDIR = 0

   // 2- PXOUT = 0 pull down enable, PXOUT = 0 pull up enable
    //3- PxREN = 0
   // PXREN set to zero to disable pull up/down resistor

   P1DIR = 0b00000000; // 1- set p1 to input (0)
   P1OUT = 0b00000000; // 2- pull down enable = 0, pull up = 1
   P1REN = 0b00101111; // 3- enable pullup/down =1 , disable pullup/down = 0

   P2DIR = 0b00000000;
   P2OUT = 0b00000000;
   P2REN = 0b01111111;

   P3DIR = 0b00000000;
   P3OUT = 0b00000000;
   P3REN = 0b11111111;

   P4DIR = 0b00000000;
   P4OUT = 0b00000000;
   P4REN = 0b11111111;

   P5DIR = 0b00000000;
   P5OUT = 0b00000000;
   P5REN = 0b11110110;

   P9DIR = 0b00000000;
   P9OUT = 0b00000000;
   P9REN = 0b11111011;

   PJDIR = 0b00000000;
   PJOUT = 0b00000000;
   PJREN = 0b11111111;

 }
////////////////////////////////////////////////////////////////////////////////
void ADC_Pins_config(){
  // Configure P9.1 for ADC to read data from tempreture sensor
  P9SEL1 |= BIT1;
  P9SEL0 |= BIT1;
}
////////////////////////////////////
void ADC_config()
{
  // Configure ADC12
  ADC12CTL0 = ADC12SHT0_2 | ADC12ON;      // ADC12SHT0_2-> sample-and-hold time=16 cycles, ADC12ON-> ADC enable
  ADC12CTL1 = ADC12SHP;                   // Source clock is sample timer
  ADC12CTL2 |= ADC12RES_2;                // ADC12RES_2->12-bit conversion results
  ADC12MCTL0 |= ADC12INCH_9 ;       // ADC12INCH_9-> A9 ADC input select; Vref = VCC = 2V
  ADC12IER0 |= ADC12IE0;           // Enable ADC conv complete interrupt , when ADC12IE0 is used the conversion result will saved At ADC12MEM0
}
//////////////////////////////////////
void Clocks_config(){
  // configure clocks by using Clock System Control Registers (CSCTLx)
  CSCTL0 = CSKEY; // Unlock clock registers
  CSCTL1 = DCOFSEL_6;                       //DCOFSEL_6=  Set DCO to 8MHz , DCOFSEL_0 = Set DCO to 1MHz, DCOFSEL_3 = Set DCO to 4MHz
  CSCTL2 = SELA__VLOCLK | SELS__DCOCLK | SELM__DCOCLK; // SELA__VLOCLK = ACLK Source Select VLOCLK (10-kHz typical frequency),SMCLK = MCLK = DCO (1MHz)
  CSCTL3 = DIVA__8 | DIVS__1 | DIVM__1;     // DIVA_8 = ACLK Source Divider f(ACLK)/8 = 10kHz/8 = 1.25kHz/s = 1250 Hz/s, DIVS__1= set SMCLK divider to 1 ,  DIVM__1= set MCLK divider to1
  CSCTL4 &= ~VLOOFF; // 0b = VLO(Internal Very-Low-Power Low-Frequency Oscillator) is on // VLO=10-kHz
  CSCTL0_H = 0x00;  // Lock clock registers// Write access is disabled by writing an incorrect password in byte mode to the CSCTL0 upper byte (CSCTL0_H).
}
//////////////////////////////////////
void TimerA1_config(){

  // Configure TimerA0 and its interrupt
  TA1R = 0;        // reset the counter
  TA1CTL = TASSEL_1 + MC__UP + ID__2; //TA0CTL-> Timer A0 Control Registers, TASSEL_1-> Timer A clock source select 1 =ACLK, MC__UP-> Timer counts up to the value in  TAxCCR0 and count down to 0,
  //  ID__2 -> clock divider by 2, 1250 Hz/2= 625 Hz/s
  TA1CCR0 = 3125; //3125=6s  TA0CCR0 (Timer A0 Capture Compare Register 0)-> 16-bit counter should not exced 65536 = 2^16 , since the clock is 625 Hz/s and the timer count mode is up 625 gives 1 seconds
  // note that VLOCLK is not Very accurate. you can test that by toggling a pin in the loop and use the scope to watch that pin to know the exact time for the timer
  TA1CCTL0 = CCIE;          //set TA0CCTL0->Timer_A0 Capture/Compare Control 0 Register to CCIE-> Capture/compare interrupt enable
  TA1CTL |=TAIE; // TAIE-> Timer_A interrupt enable. This bit enables the TAIFG interrupt request, 0b = Interrupt disabled, 1b = Interrupt enabled

}
//////////////////////////////////////////////////////////
// void Radio_Pins_config(){
// // P3.4, P3.5,P3.6 as input
//   P3DIR &= ~BIT4;
//   P3DIR &= ~ BIT5;
//   P3DIR &= ~ BIT6;
//   // PJ.2 (cs) as input
//   PJDIR &= ~BIT2 ;
// }

void Radio_Pins_config(){
// P1.4, P1.6,P1.7 as input
  P1DIR &= ~BIT4;
  P1DIR &= ~ BIT6;
  P1DIR &= ~ BIT7;
  // P5.3 (cs) as input
  P5DIR &= ~BIT3 ;
}
////////////////////////////////////////////////////////////

///////////////////////////////////////
// for Interrupt service routine, don't use #pragma, it does not work with GNU compiler (gcc). it works only with TI compiler.
// use  "__attribute__" instead
/////////////////////////////////////////////////////////////////////
//Interrupt service routine for Timer_A1 to wake up from LPM3 every 2 seconds
 void __attribute__ ((interrupt(TIMER1_A0_VECTOR))) Timer_A1(void)
 {

         TA1CTL |= TACLR; // TACLR-> to clear TAR(Timer A Register), the clock divider logic (the divider setting remains unchanged), and the count direction
         TA1CTL &= ~TAIFG; // TAIFG-> Timer_A interrupt flag, 0b = No interrupt pending
         __bic_SR_register_on_exit(LPM3_bits); //  Exit LPM3 with enabling interrupt

 }
 ///////////////////////////////////////////////////////////////////
 //Interrupt service routine for ADC12
  void __attribute__ ((interrupt(ADC12_VECTOR))) ADC12_ISR (void)
 {
 __bic_SR_register_on_exit(LPM0_bits); // Exit LPM0

 }
 ///////////////////////////////////////////////////////
