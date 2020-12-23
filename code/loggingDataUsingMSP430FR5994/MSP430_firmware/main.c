#include <msp430fr5994.h>
#include "serialmonitor.h"
#define bitSet(value, bit) ((value) |= (1UL << (bit)))
#define bitClear(value, bit) ((value) &= ~(1UL << (bit)))
int8_t currentData , previousData =-1;
uint8_t logData[2];
int main(void){

	WDTCTL = WDTPW + WDTHOLD;				//Stop watchdog timer

	P5DIR &=~BIT7;                        // set VCC P5.7 as input
	P4DIR &=~BIT4;                        // set Radio_INT P4.4 as input
	P5DIR &=~BIT3;                        // set Radio_Gate P5.3 as input
  P5DIR &=~BIT0;                        // set TempSensor_Gate P5.0 as input
  P5DIR &=~BIT1;                        // set TempSensor_INT P5.1 as input
  PM5CTL0 &= ~LOCKLPM5;						//Free or unlock pins from high Impedance

	configureClockAndUART();				// Set clock speed and UART

	while(1)
	{

		if (P5IN & BIT7) //if VCC is high
			 {

				 bitSet(currentData,0); //set bit0 =1

				 }

				 else{

						bitClear(currentData,0); //set bit0 =0
				 }
			 ///////////////////////////////////////////////
				 if (P5IN & BIT1) // if TempSensor_INT is high
			 {

				 bitSet(currentData,1); //set bit1 =1

				 }

				 else{

						bitClear(currentData,1); //set bit1 =0
				 }

			 ////////////////////////////////////////////
				 if (P4IN & BIT4) // if Radio_INT is high
			 {

				 bitSet(currentData,2); //set bit2 =1

				 }

				 else{

						bitClear(currentData,2); //set bit2 =0
				 }

			 ///////////////////////////////////////////
				if (P5IN & BIT0)// if TempSensor_Gate is high
			 {

				 bitSet(currentData,3); //set bit3 =1

				 }

				 else{

						bitClear(currentData,3); //set bit3 =0
				 }


			 ///////////////////////////////////////////
				if (P5IN & BIT3)// if Radio_Gate is high
			 {

				 bitSet(currentData,4); //set bit4 =1

				 }

				 else{

						bitClear(currentData,4); //set bit4 =0
				 }


			 ////////////////////////////////////////////
					 if (currentData != previousData)
					 {


							previousData = currentData;
							logData[0]=currentData;
							logData[1]= 0xFF;
						  Serial_print(logData, 2);  // send the reading through serial port to the pc
					 }

	//	__delay_cycles(800000);
	}

	return 0;
}
