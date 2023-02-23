#include <msp430fr5994.h>
#include "../UART/serialmonitor.h"
#include "../../radio_lib/cc1101.h"
#define sizetx 18


uint8_t RX_buffer[sizetx]={0};
uint8_t timeStamp;
uint16_t GT_counter;
uint8_t reading;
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
  //printStr("Done Initializing");
  //Continuous loop
  for(;;){
    //Check if we receive something
    if(CheckReceiveFlag())
		{
      if(ReceiveData(RX_buffer))
			{
				//printStr("Packet Received");

				 led_toggle();
                //                if(RX_buffer[0]== 44){
                //                    printStr("SmallCap+Stash");
                //                }
                //                if(RX_buffer[0]== 55){
                //                    printStr("LargeCap+Stash");
                //                }
                //                if(RX_buffer[0]== 66){
                //                    printStr("SmallUFOP+Stash");
                //                }
                //                if(RX_buffer[0]== 77){
                //                    printStr("LargeUFOP");
                //                }
                //                if(RX_buffer[0]== 88)
                //                {
                //                    printStr("LargeCap");
                //                }
                //                if(RX_buffer[0]== 99)
                //                {
                //                    printStr("SmallUFOP");
                //                }
                printNum(RX_buffer[0]);  //deviceID
//         GT_counter = (((uint16_t) RX_buffer[1]) & 0xff) | (((uint16_t)RX_buffer[2]) << 8);
//				 printNum(GT_counter);
                printNum(RX_buffer[1]);
          for (i=2; i< sizetx; i+=2)
					{
            timeStamp = (uint8_t) RX_buffer[i];
            reading = (uint8_t) RX_buffer[i+1];
             
            printNum(timeStamp);
            printNum(reading);

				  }
                printNewline();
      }

      RxOn();
    }
  }
}
