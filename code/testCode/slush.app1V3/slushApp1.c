
/* This App is written to evaluate the slush Cap project in term of continuous sensing.
This App for sensing tempreture every ~5 seconds using TimerA0 and write it to FRAM when there are at least 10 readings. Then sends all readings when the radio is avilable
This App runs on msp430fr5989 at 8MHz .
This code is written by Arwa Alsubhi, December, 2019.
*/


#include <msp430fr5989.h>
#include <stdint.h>
#include "cc1101.h"


#define TX_BUFFER_SIZE 21  // 61 is the maximum radio PK size
void Ports_config();
void Ports_INT_config();
void TimerA_config();
void Clocks_config();
void ADC_Pins_config();
void ADC_config();
void Radio_Pins_config();

uint8_t TX_buffer[TX_BUFFER_SIZE] = {0};
uint8_t __attribute__((persistent)) FRAMBuffer1[TX_BUFFER_SIZE]={0}; // set the size of  FRAM buffer as the TX radio buffer

uint8_t i=0, current_index=0;
int32_t ADC_value=0;
int32_t temp=0;


int main(void)
{
WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
PM5CTL0 &= ~LOCKLPM5;
FRAMBuffer1[0]=88; //77 = smallCap , 88 = slushCap ,99 = largeCap
Ports_config(); //  setting all unused ports as input with pull down resistors and the used ones as input only
Clocks_config(); // configure the clocks first in order to configure the TimerA0
TimerA_config(); // configure TimerA0
ADC_config();

PJDIR |= BIT1; // set Radio Gate(PJ.1) as output
P5DIR |= BIT0; // set tempreture Gate P5.0 as output
P3DIR &=~BIT3;                        // set Radio_INT P3.3 as input
P2DIR &=~BIT7;                        // set TempSensor_INT P2.7 as input

 for(;;)
 {

     __bis_SR_register(LPM3_bits | GIE); // Enter LPM3 w/ interrupts
   // if (P2IN & BIT7) // if the tempreture sensor capacitor is charged P2.7
   //  {
      // ADC_Pins_config();
     //turn on the tempreture sensor by driving the gate high
      P5OUT |=BIT0;
     __delay_cycles(10000); // wait 1ms
     // Enable and start a single conversion
    //  ADC12CTL0 |= ADC12SC| ADC12ENC;
    // _bis_SR_register(LPM0_bits | GIE); // LPM0, ADC12_ISR will force exit
    //  ADC_value = ADC12MEM0; // Save MEM0
      P5OUT &= ~BIT0; // turn off the tempreture sensor by driving the gate low
    //  ADC12CTL0 &= ~ADC12ENC;                  //disable ADC conversion
      //P9DIR &= ~BIT1;                          // set up ADC pin P9.1 as input
      //temp = (((ADC_value *2000L)/4096L)-500L)/10L; // convert ADC reading to tempreture in C
      // for (i=1; i<TX_BUFFER_SIZE; i++)
      // {
      //
      //  FRAMBuffer1[i]=i;
      //
      // }
      // if (FRAMBuffer1[1]< TX_BUFFER_SIZE) // if the FRAM buffer is not full
      // {
      // current_index = FRAMBuffer1[1]+3 ;
      // FRAMBuffer1[current_index] = (uint8_t)temp ;       /* write current reading to FRAM */
      // FRAMBuffer1[1] +=1;                   /*increment current index in FRAM  */
      // FRAMBuffer1[2] +=1;             /* increment # of reading in FRAM */
      // }
      // else{ // if the FRAM  reaches the end, starts replacing the old values with new ones
      //   FRAMBuffer1[1] = 0 ;     /* reset the current index and write it to FRAM*/
      //   current_index = FRAMBuffer1[1]+3 ;
      //   FRAMBuffer1[current_index] = (uint8_t)temp ;     /* write current reading to FRAM */
      //   FRAMBuffer1[1] +=1;                   //increment current index in FRAM
      //   FRAMBuffer1[2] +=1 ;      /* increment # of readings in FRAM */
      // }


     //}//end tempreture sensor capacitor

      // if ((P3IN & BIT3) ) // && (FRAMBuffer1[2] > 15 ) if the radio capacitor is charged and at least have 10 reading stored in FRAM
      // {
      //   // loading FRAM contents to TXbuffer
      //   for (i=0; i<TX_BUFFER_SIZE; i++)
      //   {
      //    TX_buffer[i] = i;
      //   }

      //turn on the radio by driving the gate high
      PJOUT |=BIT1;
     // __delay_cycles(1);
      __delay_cycles(10000);
     //   //Radio startup
     //  Init();
     // SetDataRate(4); // Needs to be the same in Tx and Rx
     // SetLogicalChannel(10); //  0Needs to be the same in Tx and Rx
     // SetTxPower(4); // where 0 is the maximum and 7 is the minimum
     // __delay_cycles(1);
     // SendData(TX_buffer, TX_BUFFER_SIZE);
     //turn off the radio by driving the gate low
      PJOUT &= ~BIT1;
     // configure all SPI pins of the Radio as input to save power
    //  Radio_Pins_config();
       //wipe all data from FRAM after sending
      // for (i=1; i<TX_BUFFER_SIZE; i++)
      // {
      //  FRAMBuffer1[i]=0;
      // }

    //  }//end radio gate checking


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
   P1REN = 0b11111101; // 3- enable pullup/down =1 , disable pullup/down = 0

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
////////////////////////////////////////
void TimerA_config(){

  // Configure TimerA0 and its interrupt
  TA0R = 0;        // reset the counter
  TA0CTL = TASSEL_1 + MC__UP + ID__2; //TA0CTL-> Timer A0 Control Registers, TASSEL_1-> Timer A clock source select 1 =ACLK, MC__UP-> Timer counts up to the value in  TAxCCR0 and count down to 0,
  //  ID__2 -> clock divider by 2, 1250 Hz/2= 625 Hz/s
  TA0CCR0 = 3125; //  TA0CCR0 (Timer A0 Capture Compare Register 0)-> 16-bit counter should not exced 65536 = 2^16 , since the clock is 625 Hz/s and the timer count mode is up 625 gives 1 seconds
  // note that VLOCLK is not Very accurate. you can test that by toggling a pin in the loop and use the scope to watch that pin to know the exact time for the timer
  TA0CCTL0 = CCIE;          //set TA0CCTL0->Timer_A0 Capture/Compare Control 0 Register to CCIE-> Capture/compare interrupt enable
  TA0CTL |=TAIE; // TAIE-> Timer_A interrupt enable. This bit enables the TAIFG interrupt request, 0b = Interrupt disabled, 1b = Interrupt enabled

}
//////////////////////////////////////////////////////////
void Radio_Pins_config(){
  P3DIR &= ~(BIT4 | BIT5 | BIT6);                    // P3.4, P3.5,P3.6 as input
  PJDIR &= ~BIT2 ;                                      // PJ.2 (cs) as input
  }
////////////////////////////////////////////////////////////

// for Interrupt service routine, don't use #pragma, it does not work with GNU compiler (gcc). it works only with TI compiler.
// use  "__attribute__" instead
/////////////////////////////////////////////////////////////////////
//Interrupt service routine for Timer_A0 to wake up from LPM3
 void __attribute__ ((interrupt(TIMER0_A0_VECTOR))) Timer_A(void)
 {
         TA0CTL |= TACLR; // TACLR-> to clear TAR(Timer A Register), the clock divider logic (the divider setting remains unchanged), and the count direction
         TA0CTL &= ~TAIFG; // TAIFG-> Timer_A interrupt flag, 0b = No interrupt pending
         //TimeCounter +=1;
         __bic_SR_register_on_exit(LPM3_bits | GIE); //  Exit LPM3 with enabling gloable interrupt

 }
 ///////////////////////////////////////////////////////////////////
 //Interrupt service routine for ADC12
  void __attribute__ ((interrupt(ADC12_VECTOR))) ADC12_ISR (void)
 {
 __bic_SR_register_on_exit(LPM0_bits | GIE); // Exit LPM0 with enabling gloable interrupt

 }

 //////////////////////////////////////////////
