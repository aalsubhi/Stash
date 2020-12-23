#include <msp430fr5989.h>
#include <stdint.h>


volatile uint8_t TempCap = 0;
int32_t temp=0;
int32_t ADC_value=0;
void Ports_config();

void PortsINT_config();
void TimerA_config();
void ADC_Pins_config();
void ADC_config();

int main(void)
{
WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
PM5CTL0 &= ~LOCKLPM5;
Ports_config(); //  setting all ports as input with pull down resistors
ADC_Pins_config();
ADC_config();
 //PJDIR |= BIT1; // set P3_Gate PJ.1 as output
 P5DIR |= BIT0; // set P2_Gate P5.0 as output






 for(;;)
 {

     //turn on the tempreture sensor by driving the gate high
     if (P2IN & BIT7) // if the tempreture sensor capacitor is charged
     {
       P5OUT |=BIT0;
      //PJOUT |=BIT1;
      __delay_cycles(1000);
      // put delay to let tempreture sensor settle
      ADC12CTL0 |= ADC12ENC | ADC12SC; // Sampling and conversion start
      __bis_SR_register(LPM0_bits + GIE); // LPM0, ADC12_ISR will force exit
    //   __no_operation();                   // For debugger
    // Poll busy bit waiting for conversion to complete (use this instade of interrupts)
    // while ( ADC12BUSY) {
    //   i++;
    // }
     ADC_value = ADC12MEM0; // Save MEM0
     //temp = ADC_value *0.488; // Adc * 2000(mv)/4096,  2000mv becuse the Flicker's mcu runs at 2V, 12 bits Adc = 2^12 = 4096
  //  temp = (((ADC_value *2000L)/4096L)-500L)/10L;
  // temp = ADC_value *2000L;
  // temp/=4096L;
  // temp -= 500L;
  // temp /=10L;
  //  TempCap =0;
    }

    //turn off the tempreture sensor by driving the gate low
  	  P5OUT &= ~BIT0;

 }//end for loop


}//end main

 void Ports_config(){

   // setting all ports as input with pull down resistors

     P1DIR = 0; // 1- set p1 to input (0)
     P1REN = 0xFF; // 2- 0xff to enable pull up/down resistors for all 8 bits of p1
     P1OUT = 0; // 3- pull down enable (0)

     P2DIR = 0;
     P2REN = 0xFF;
     P2OUT = 0;

     P3DIR = 0;
     P3REN = 0xFF;
     P3OUT = 0;

     P4DIR = 0;
     P4REN = 0xFF;
     P4OUT = 0;

     P5DIR = 0;
     P5REN = 0xFF;
     P5OUT = 0;

     P6DIR = 0;
     P6REN = 0xFF;
     P6OUT = 0;

     P7DIR = 0;
     P7REN = 0xFF;
     P7OUT = 0;

     P8DIR = 0;
     P8REN = 0xFF;
     P8OUT = 0;

     P9DIR = 0;
     P9REN = 0xFF;
     P9OUT = 0;

     PJDIR = 0;
     PJREN = 0xFF;
     PJOUT = 0;



 }


///////////////////////////////////////////////////////////

void ADC_Pins_config(){
  // Configure P1.1 for ADC to read data from tempreture sensor
  P1SEL1 |= BIT1;
  P1SEL0 |= BIT1;
}
////////////////////////////////////
void ADC_config(){

  // Configure ADC12
  ADC12CTL0 = ADC12SHT0_2 | ADC12ON;      // ADC12SHT0_2-> sample-and-hold time=16 cycles, ADC12ON-> ADC enable
  ADC12CTL1 = ADC12SHP;                   // Source clock is sample timer
  ADC12CTL2 |= ADC12RES_2;                // ADC12RES_2->12-bit conversion results
  ADC12MCTL0 |= ADC12INCH_1 ;       // ADC12INCH_1-> A1 ADC input select; Vref = VCC = 2V
  ADC12IER0 |= ADC12IE0;                  // Enable ADC conv complete interrupt

}
//////////////////////////////////////

 void __attribute__ ((interrupt(ADC12_VECTOR))) ADC12_ISR (void)
{
__bic_SR_register_on_exit(LPM0_bits); // Exit CPU

}
