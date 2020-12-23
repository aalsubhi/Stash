#include <msp430fr5994.h>
#include "../UART/serialmonitor.h"
#include "../../radio_lib/cc1101.h"
#define sizetx 18


uint8_t RX_buffer[sizetx]={0};
int8_t temp;
void led_init()
{
	P1DIR |= BIT0;
}

void led_on(){
	P1OUT |= BIT0;
}

void led_off(){
	P1OUT &= ~BIT0;
}

void led_toggle(){
	P1OUT ^= BIT0;
}

int main()

{
  uint8_t i;

  WDTCTL = WDTPW | WDTHOLD;             //stop the watchdog timer
  PM5CTL0 &= ~LOCKLPM5;                 //Free or unlock pins from high Impedance

  led_init();
	configureClockAndUART();                    // Initial serial monitor debugging in serialmonitor.c

  //initialize CC1101 Radio
  Init();
  SetDataRate(4); // Needs to be the same in Tx and Rx
  SetLogicalChannel(10); // Needs to be the same as receiver
	__delay_cycles(1);
  RxOn();
   printStr("Done Initializing");
  //Continuous loop
  for(;;){
    //Check if we receive something
    if(CheckReceiveFlag()){
      if(ReceiveData(RX_buffer))
			{  printStr("Packet Received");
				 led_toggle();

				 // uint16_t  light_Level  = ((uint16_t)(RX_buffer[1]) << 8)
				 //               + ((uint16_t)(RX_buffer[0]));
				 // printNum(light_Level);
				 for (int i = 0; i<sizetx; i++)
				 {
              printNum(RX_buffer[i]);

				 }


      }
			printStr("End of Radio Packet.....");
      RxOn();
    }
  }
}
