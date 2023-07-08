
/* This App is written to evaluate the slush Cap project in term of continuous sensing.
This App for sensing tempreture every ~5 seconds using TimerA0 (fires every 0.5s) and CusTARD. Then write it to FRAM. When the radio is avilable, sends the reading
This App runs on msp430fr5989 at 8MHz .
This code is written by Arwa Alsubhi, Novmber, 2020.
*/


#include <msp430fr5989.h>
#include <stdint.h>
#include "../../../radio_lib/cc1101.h"

// 1s:962,957,958, 2s:936,930,930 , 3s: 908,900,901, 4s:885,874,865, 5s:860,848,849 , 6s:834,824,826, 7s:804,803,803 , 8s:783,783,783, 9s:762,762,761 , 10s:743,743,743
#define TX_BUFFER_SIZE 18  // 61 is the maximum radio PK size
void Ports_config();
void Ports_INT_config();
void TimerA_config();
void Clocks_config();
void ADC_config();
void Time_ADC_Pin_config();
void TempSensor_ADC_Pin_config();
void Radio_Pins_config();
//////////////////////////////////////////////////////
uint8_t TX_buffer[TX_BUFFER_SIZE] = {0};
uint8_t __attribute__((section(".persistent"))) FRAMBuffer1[TX_BUFFER_SIZE+1]={0}; // set the size of  FRAM buffer as the TX radio buffer
uint8_t __attribute__((section(".persistent")))  CusTARD[237]={100, 99, 98, 98, 97, 96, 95, 94, 93, 92, 91, 90, 89, 88, 87, 87, 86, 85, 84, 83, 82, 81, 81, 80, 79, 78, 77, 77, 76, 75, 74, 74, 73, 72, 71, 71, 70, 69, 68, 68, 67, 66, 66, 65, 64, 64, 63, 62, 62, 61, 60, 60, 59, 58, 58, 57, 56, 56, 55, 55, 54, 53, 53, 52, 52, 51, 51, 50, 49, 49, 48, 48, 47, 47, 46, 46, 45, 45, 44, 44, 43, 43, 42, 42, 41, 41, 40, 40, 39, 39, 38, 38, 37, 37, 36, 36, 36, 35, 35, 34, 34, 33, 33, 33, 32, 32, 31, 31, 31, 30, 30, 29, 29, 29, 28, 28, 28, 27, 27, 26, 26, 26, 25, 25, 25, 24, 24, 24, 23, 23, 23, 22, 22, 22, 21, 21, 21, 20, 20, 20, 19, 19, 19, 19, 18, 18, 18, 17, 17, 17, 17, 16, 16, 16, 15, 15, 15, 15, 14, 14, 14, 14, 13, 13, 13, 13, 12, 12, 12, 12, 11, 11, 11, 11, 11, 10, 10, 10, 10, 9, 9, 9, 9, 9, 8, 8, 8, 8, 8, 7, 7, 7, 7, 7, 6, 6, 6, 6, 6, 5, 5, 5, 5, 5, 4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0};


uint8_t i=0, current_index=0;
uint16_t ADC_value=0;
int32_t temp= 0;


int main(void)
{
WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
PM5CTL0 &= ~LOCKLPM5;
FRAMBuffer1[1]= 77; //77 = smallCap , 88 = slushCap ,99 = largeCap
Ports_config(); //  setting all unused ports as input with pull down resistors and the used ones as input only
Clocks_config(); // configure the clocks first in order to configure the TimerA0
TimerA_config(); // configure TimerA0
ADC_config();
Time_ADC_Pin_config();
//////////////////////////////////////////////////
P2DIR |= BIT0; // set Time_Charge(P2.0) as output
// get Time ADC reading
// Note that  ADC12CTL0 ,  ADC12CTL1 and ADC12MCTL0 Can be modified only when ADC12ENC = 0.
ADC12CTL0 &= ~ADC12ENC;                  //disable ADC conversion
ADC12MCTL0 |= ADC12INCH_3 ;      // ADC12INCH_3-> A3 ADC input select; Vref = VCC = 2V
// Enable ADC and start a single conversion
 ADC12CTL0 |= ADC12SC| ADC12ENC;
 _bis_SR_register(LPM0_bits | GIE); // LPM0, ADC12_ISR will force exit
 ADC_value = ADC12MEM0; // Save MEM0
 ADC12CTL0 &= ~ADC12ENC;                  //disable ADC conversion
 ADC12MCTL0 &= ~ADC12INCH_3 ;       // deselct A3 so we can use another ADC channel for the tempreture sensor
 P1DIR &=~ BIT3;  // set Time_ADC as input to conserve power

//add the estimated time off counter to the value in FRAM. each second counted by 2. TimerA fires each 0.5s
FRAMBuffer1[0] += CusTARD[(ADC_value>>2)]; //get estimated time off counter

//P4DIR |= BIT1;
P5DIR |= BIT0; // set Radio Gate(P5.0) as output
PJDIR |= BIT1; // set tempreture Gate PJ.1 as output
P2DIR &=~BIT7;                        // set Radio_INT P2.7 as input
P3DIR &=~BIT3;                        // set TempSensor_INT P3.3 as input

//start to charge the time keeper cap by driving Time charge pin high
P2OUT |=BIT0;

 for(;;)
 {

     __bis_SR_register(LPM3_bits | GIE); // Enter LPM3 w/ interrupts
   if (P3IN & BIT3) //check if the tempreture sensor is charged
    {
      TempSensor_ADC_Pin_config();
      //P4OUT |= BIT1;
      // Note that  ADC12CTL0 ,  ADC12CTL1 and ADC12MCTL0 Can be modified only when ADC12ENC = 0.
      ADC12CTL0 &= ~ADC12ENC;                  //disable ADC conversion
      ADC12MCTL0 |= ADC12INCH_2 ;       // ADC12INCH_2-> A2 ADC input select; Vref = VCC = 2V
     //turn on the tempreture sensor by driving the gate high
      PJOUT |=BIT1;
     __delay_cycles(5000); // wait 0.625 ms where typical temp turn on is 0.5 ms
     // Enable and start a single conversion
      ADC12CTL0 |= ADC12SC| ADC12ENC;
     _bis_SR_register(LPM0_bits | GIE); // LPM0, ADC12_ISR will force exit
      ADC_value = ADC12MEM0; // Save MEM0
      PJOUT &= ~BIT1; // turn off the tempreture sensor by driving the gate low

      ADC12CTL0 &= ~ADC12ENC;                  //disable ADC conversion
      ADC12MCTL0 &= ~ADC12INCH_2 ;       // deselct A2
      P1DIR &= ~BIT2;                          // set up ADC pin P1.2 as input to save power
      temp = (((ADC_value *2000L)/4096L)-500L)/10L; // convert ADC reading to tempreture in C
       //P4OUT &= ~ BIT1;
      if (FRAMBuffer1[2]==0){
           FRAMBuffer1[2]=4; // set current index to 4 becuse the first 3 elements of the FRAMBuffer are used
         }

      if (FRAMBuffer1[2] < TX_BUFFER_SIZE+1) // if the FRAM buffer is not full
      {
          current_index = FRAMBuffer1[2];
          FRAMBuffer1[current_index] = (uint8_t)temp ;       // write current reading to FRAM
          FRAMBuffer1[2] +=1;                   //increment current index in FRAM
          FRAMBuffer1[3] +=1;             // increment # of reading in FRAM
      }
      else{ // if the FRAM  reaches the end, starts replacing the old values with new ones
          FRAMBuffer1[2] = 4 ;     //reset the current index and write it to FRAM
          current_index = FRAMBuffer1[2];
          FRAMBuffer1[current_index] = (uint8_t)temp ;     // write current reading to FRAM
          FRAMBuffer1[2] +=1;                   //increment current index in FRAM
          FRAMBuffer1[3] +=1 ;      //increment # of readings in FRAM
      }
      FRAMBuffer1[0] =0;

      }//end tempreture sensor capacitor

      if ( (P2IN & BIT7)  && (FRAMBuffer1[3] > 2) ) // if the radio capacitor is charged..  and at least have 2 reading stored in FRAM
      {
        //loading FRAM contents to TXbuffer
        for (i=0; i<TX_BUFFER_SIZE; i++)
        {
         TX_buffer[i] = FRAMBuffer1[i+1];
        }

      //__delay_cycles(20000); // wait 3ms to avoid collision with other node
      //turn on the radio by driving the gate high
      P5OUT |=BIT0;
     __delay_cycles(1);
       //Radio startup
     Init();
     SetDataRate(4); // Needs to be the same in Tx and Rx
     SetLogicalChannel(10); //  0Needs to be the same in Tx and Rx
     SetTxPower(4); // where 0 is the maximum and 7 is the minimum
     __delay_cycles(1);
     SendData(TX_buffer, TX_BUFFER_SIZE);
     //turn off the radio by driving the gate low
      P5OUT &= ~BIT0;
    // configure all SPI pins of the Radio as input to save power
     Radio_Pins_config();
       //wipe all data from FRAM after sending
      for (i=2; i<TX_BUFFER_SIZE+1; i++)
      {
       FRAMBuffer1[i]=0;
      }
      }//end radio gate checking
  }//end for loop
}//end main
////////////////////////////////////////////////////////////////////
 void Ports_config(){

   // setting unused  ports as input with pull down resistors
   //1- PXDIR = 0

   // 2- PXOUT = 0 pull down enable, PXOUT = 0 pull up enable
    //3- PxREN = 0
   // PXREN set to zero to disable pull up/down resistor
   //
   P1DIR = 0b00000000; // 1- set p1 to input (0)
   P1OUT = 0b00000000; // 2- pull down enable = 0, pull up = 1
   P1REN = 0b00100011; // 3- enable pullup/down =1 , disable pullup/down = 0

   P2DIR = 0b00000000;
   P2OUT = 0b00000000;
   P2REN = 0b01111110;

   P3DIR = 0b00000000;
   P3OUT = 0b00000000;
   P3REN = 0b11110111;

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
   PJREN = 0b11111101;

 }

////////////////////////////////////////////////////////////////////////////////
void Time_ADC_config()
{

  // Configure ADC12
  ADC12CTL0 &= ~ADC12ENC;
  ADC12CTL0 = ADC12SHT0_2 | ADC12ON;      // ADC12SHT0_2-> sample-and-hold time=16 cycles, ADC12ON-> ADC enable
  ADC12CTL1 = ADC12SHP;                   // Source clock is sample timer
  ADC12CTL2 |= ADC12RES_2;                // ADC12RES_2->12-bit conversion results
  ADC12MCTL0 |= ADC12INCH_3 ;       // ADC12INCH_3-> A3 ADC input select; Vref = VCC = 2V
  ADC12IER0 |= ADC12IE0;           // Enable ADC conv complete interrupt , when ADC12IE0 is used the conversion result will saved At ADC12MEM0


}
////////////////////////////////////
void ADC_config()
{
  // Configure ADC12
  ADC12CTL0 = ADC12SHT0_2 | ADC12ON;      // ADC12SHT0_2-> sample-and-hold time=16 cycles, ADC12ON-> ADC enable
  ADC12CTL1 = ADC12SHP;                   // Source clock is sample timer
  ADC12CTL2 |= ADC12RES_2;                // ADC12RES_2->12-bit conversion results
  ADC12IER0 |= ADC12IE0;           // Enable ADC conv complete interrupt , when ADC12IE0 is used the conversion result will saved At ADC12MEM0
}
/////////////////////////////
void Time_ADC_Pin_config()
{
  // Configure P1.3 for ADC to read data from Time_ADC
  P1SEL1 |= BIT3;
  P1SEL0 |= BIT3;
}

//////////////////////////////////////////
void TempSensor_ADC_Pin_config()
{
  // Configure P1.2 for ADC to read data from tempreture sensor
  P1SEL1 |= BIT2;
  P1SEL0 |= BIT2;
}
/////////////////////////////////////
/*
uint8_t getTimeOFF (uint16_t ADCvalue){

  // 1s:962,957,958, 2s:936,930,930 , 3s: 908,900,901, 4s:885,874,865, 5s:860,848,849 , 6s:834,824,826, 7s:804,803,803 , 8s:783,783,783, 9s:762,762,761 , 10s:743,743,743

  uint8_t counter;
  if (ADCvalue >= 980)
  {
    // it is been less than 1s off
    counter = 0;
    return counter;
  }
  else if (ADCvalue <= 970 && ADCvalue >= 950 )
  {
    //it is been 1s off
    counter = 2;
    return counter;
  }

  else if (ADCvalue <= 940 && ADCvalue >= 920 )
  {
    //it is been 2s off
    counter = 4;
    return counter;
  }

  else if (ADCvalue <= 919 && ADCvalue >= 895 )
  {
    //it is been 3s off
    counter = 6;
    return counter;
  }

  else if (ADCvalue <=890 && ADCvalue >= 865 )
  {
    //it is been 4s off
    counter = 8;
    return counter;
  }

  else if (ADCvalue <=860 && ADCvalue >= 830 )
  {
    //it is been 5s off
    counter = 10;
    return counter;
  }

  else{
    //it is been more than 5s off
    counter = 12;
    return counter;
  }

}
*/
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
  TA0CCR0 = 312; //  0.5s, TA0CCR0 (Timer A0 Capture Compare Register 0)-> 16-bit counter should not exced 65536 = 2^16 , since the clock is 625 Hz/s and the timer count mode is up 625 gives 1 seconds
  // note that VLOCLK is not Very accurate. you can test that by toggling a pin in the loop and use the scope to watch that pin to know the exact time for the timer
  TA0CCTL0 = CCIE;          //set TA0CCTL0->Timer_A0 Capture/Compare Control 0 Register to CCIE-> Capture/compare interrupt enable
  TA0CTL |=TAIE; // TAIE-> Timer_A interrupt enable. This bit enables the TAIFG interrupt request, 0b = Interrupt disabled, 1b = Interrupt enabled

}
//////////////////////////////////////////////////////////
void Radio_Pins_config(){
  // P1.4, P.6, P1.7 , P5.3 as input
  P1DIR &= ~BIT6; //MOSI
  P1DIR &= ~ BIT7; //MISO
  P1DIR &= ~BIT4; // SCLK
  P5DIR &= ~BIT3 ;  // CS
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

         FRAMBuffer1[0] +=1;
         if(FRAMBuffer1[0]>=10)
         {
           __bic_SR_register_on_exit(LPM3_bits | GIE); //  Exit LPM3 with enabling gloable interrupt
         }

 }
 ///////////////////////////////////////////////////////////////////
 //Interrupt service routine for ADC12
  void __attribute__ ((interrupt(ADC12_VECTOR))) ADC12_ISR (void)
 {
 __bic_SR_register_on_exit(LPM0_bits| GIE); // Exit LPM0 with enabling gloable interrupt

 }

 //////////////////////////////////////////////
