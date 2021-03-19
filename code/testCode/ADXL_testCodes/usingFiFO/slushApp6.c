
/* This App is written to evaluate the slush Cap project in term of continuous sensing.
 This App for sensing human activity using accelerometer every ~2 seconds using a accelerometer_INT and CusTARD. Then write the sum of the axses to FRAM. When the radio is avilable, sends the whenever there is a new sum.
 
 This App runs on msp430fr5989 at 8MHz .
 This code is written by Arwa Alsubhi, Feb, 2021.
 */


#include <msp430fr5989.h>
#include <stdint.h>
#include "../../../../radio_lib/cc1101.h"
#include <stdlib.h>

#define FIFO_CONTROL_REGISTER 0x28
#define FIFO_SAMPLES_REGISTER 0x29
#define FIFO_ENTRIES_REGISTER 0x0c
#define INTMAP1_REGISTER 0x2a
#define FILTER_CONTROL_REGISTER 0x2C
#define TIMERA0_THRESHOLD 10
#define TX_BUFFER_SIZE 12  // 61 is the maximum cc1101 radio PK size
#define FRAM_BUFFER_SIZE 9
#define SAMPLES  0x1A // 0x1A= 26

//////functions declaration/////////////////
void Ports_config();
void TimerA_config();
void Clocks_config();
void Time_ADC_pins_config();
void ADC12_config();
void Radio_Pins_config();
void ACCEL_SPI_config();
void ADXL362begin();
void ADXL362beginMeasure();
void ADXL362SPIwriteOneRegister(uint8_t regAddress, uint8_t regValue);
uint8_t ADXL362SPIreadOneRegister(uint8_t regAddress);
void delayMillisec(unsigned long millis); /* delayMilliss */
inline static uint8_t SPItransfer(uint8_t _data);
void ACCEL_DATA_pinINT_config();
void ADXL362readFIFO(int16_t FIFOarray[], uint8_t numberOfSamples);
void ADXL362setupFIFOandInterrupts(uint8_t FIFOsize);
void ACCEL_SPI_ON();
void ACCEL_SPI_OFF();
void ACCEL_Pins_config();
void ADXL362ClearINTs();
void DMA_SPIburstRead ( uint8_t *pBuffer, uint16_t size);
int16_t FIFO_array[SAMPLES*3];
///////////////////persistent variables declaration and initialization ///////////////////////////////////

uint8_t __attribute__((persistent)) FRAMBuffer1[FRAM_BUFFER_SIZE]={0}; // set the size of  FRAM buffer as the TX radio buffer

uint8_t __attribute__((persistent)) CusTARD[1011] ={255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 248, 244, 240, 236, 232, 228, 224, 221, 217, 214, 211, 207, 204, 201, 198, 195, 192, 189, 186, 183, 180, 178, 175, 172, 170, 167, 165, 163, 160, 158, 156, 154, 151, 149, 147, 145, 143, 141, 139, 137, 135, 134, 132, 130, 128, 127, 125, 123, 122, 120, 119, 117, 116, 114, 113, 111, 110, 108, 107, 106, 104, 103, 102, 101, 99, 98, 97, 96, 95, 94, 92, 91, 90, 89, 88, 87, 86, 85, 84, 83, 82, 81, 80, 79, 79, 78, 77, 76, 75, 74, 73, 73, 72, 71, 70, 70, 69, 68, 67, 67, 66, 65, 64, 64, 63, 62, 62, 61, 61, 60, 59, 59, 58, 58, 57, 56, 56, 55, 55, 54, 54, 53, 53, 52, 52, 51, 51, 50, 50, 49, 49, 48, 48, 47, 47, 46, 46, 46, 45, 45, 44, 44, 43, 43, 43, 42, 42, 41, 41, 41, 40, 40, 40, 39, 39, 39, 38, 38, 38, 37, 37, 37, 36, 36, 36, 35, 35, 35, 34, 34, 34, 34, 33, 33, 33, 32, 32, 32, 32, 31, 31, 31, 31, 30, 30, 30, 30, 29, 29, 29, 29, 28, 28, 28, 28, 28, 27, 27, 27, 27, 26, 26, 26, 26, 26, 25, 25, 25, 25, 25, 25, 24, 24, 24, 24, 24, 23, 23, 23, 23, 23, 23, 22, 22, 22, 22, 22, 22, 21, 21, 21, 21, 21, 21, 20, 20, 20, 20, 20, 20, 20, 19, 19, 19, 19, 19, 19, 19, 19, 18, 18, 18, 18, 18, 18, 18, 18, 17, 17, 17, 17, 17, 17, 17, 17, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

volatile uint16_t __attribute__((persistent)) EnergyEstimation = 0;
uint8_t __attribute__((persistent)) T_Counter =0;
uint16_t __attribute__((persistent)) GT_Counter =0;
uint8_t FIFO_length ;
int16_t XValue=0, YValue=0, ZValue=0, Temperature=0 ;
volatile unsigned long timerCount = 0;         /* TimerA counter in ms */
volatile uint8_t newReading =0;
////////////////////////////////////////////////////////////////////////////
int main(void)
{
    ////////////////variables declaration and initialization ////////////////////
    uint8_t i=0;
    uint8_t TX_buffer[TX_BUFFER_SIZE] = {0};
    uint16_t TimeADC=0, EstimatedTime_ins;
    
    uint8_t DeviceID = 77; //77 = smallCap , 88 = slushCap ,99 = largeCap
    uint8_t newReading =0;
    
    WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
    PM5CTL0 &= ~LOCKLPM5;
    Ports_config(); //  setting all unused ports as input with pull down resistors and the used ones as input only
    Clocks_config(); // configure the clocks first in order to configure the TimerA0
    PJDIR |= BIT1;                 // set accelerometer Gate PJ.1 as output
    //turn off the accelerometer gate by driving the gate low to discharge the bypass capcitor to recover brownout state. Or use a hardware sulotion by using switch with discharging feature . see figure 47 in the ADXL362 datasheet. 
    PJOUT &= ~BIT1;
    
    
//    P3DIR |= BIT7;                 // set  P3.7 as output for debugging

    
    
    ADC12_config(); // configure ADC12
    Time_ADC_pins_config();
    //////////////////////////////////////////////////
    // get Time ADC reading
   
    ADC12CTL0 |= ADC12SC| ADC12ENC;
    
    while(ADC12CTL1 & ADC12BUSY){
        _bis_SR_register(LPM0_bits | GIE);     // LPM0, ADC12_ISR will force exit
      }

    TimeADC = ADC12MEM0;                      // Save MEM0 value
    ADC12CTL0 &= ~ADC12ENC;                  //disable ADC conversion
    P1DIR &=~ BIT3;                // set Time_ADC as input to conserve power
    
    ////check for the high edge case
    if (TimeADC>1010)
    {
        EstimatedTime_ins = 0;
    }
    ///Ues CusTARD look up table to get the time relates to the TimeKeeper ADC reading
    else
    {
        EstimatedTime_ins = CusTARD[TimeADC];
    }
    
    T_Counter += EstimatedTime_ins;
    
    
    //shift the all readings to make a space for a new reading at the front
    for (i=FRAM_BUFFER_SIZE-1; i>5; i--)
    {
        FRAMBuffer1[i]=FRAMBuffer1[i-6];
    }
    
    
    EnergyEstimation = 0;
    
    FRAMBuffer1[0] = 0 ;   //reset
    FRAMBuffer1[1] = 0 ;   //reset
    FRAMBuffer1[2] = 0 ;   //reset

    FRAMBuffer1[3] = (uint8_t) T_Counter ;   //put the estimated time in FRAM.
    FRAMBuffer1[4] = (uint8_t)(EnergyEstimation & 0xFF); //mask to get the low byte;
    FRAMBuffer1[5] = (uint8_t)(EnergyEstimation  >> 8 ); // shift to get the high byte

    
    
    
    P5DIR |= BIT0;                 // set Radio Gate(P5.0) as output
    P2DIR &=~BIT7;                 // set Radio_INT P2.7 as input
    P2DIR |= BIT0;                  // set Time_Charge(P2.0) as output
    

    ACCEL_SPI_config();                   //configure SPI module and accelerometer pins for SPI interface
    ACCEL_DATA_pinINT_config();           // configure accelerometer Data interrupt pin
    //turn on the accelerometer gate by driving the gate high
    PJOUT |=BIT1;
    delayMillisec(5); //wait 5 ms where accelerometer takes to turn on
    ADXL362begin();
    ADXL362setupFIFOandInterrupts(SAMPLES); //configure the FIFO interrupt and size
    ADXL362beginMeasure();                  // put accelerometer on measurement mode
    ACCEL_Pins_config();             //config accelerometer pins as input to conserve power
    P2OUT |=BIT0;                   //start to charge the time keeper cap by driving Time charge pin high
   
//    P3OUT &=~ BIT7;                 // set P3.7 low for debugging
    for(;;)
    {
        
        
        T_Counter =0;
        __bis_SR_register(LPM4_bits | GIE); // Enter LPM4 w/ interrupts
//        P3OUT |= BIT7;  //set P3.7 high for debugging
        ACCEL_SPI_config();                   //configure SPI module and accelerometer pins for SPI interface
        ADXL362readFIFO(FIFO_array,SAMPLES);
        ACCEL_Pins_config();             //config accelerometer pins as input to conserve power
//        P3OUT &=~ BIT7;                 // set P3.7 low for debugging
        uint16_t i =3;
        uint16_t Xdif=0, Ydif=0, Zdif=0;
        EnergyEstimation = 0;
    
        while(i < (SAMPLES*3))
        {
            Xdif += abs(FIFO_array[i]-FIFO_array[i-3]);
            Ydif += abs(FIFO_array[i+1]-FIFO_array[i-2]);
            Zdif += abs(FIFO_array[i+2]- FIFO_array[i-1]);
            i +=3;
        }
        
        EnergyEstimation +=(Xdif+Ydif+Zdif);
        
        if(FRAMBuffer1[0] >= 250 || EnergyEstimation > 45535)
        {
            //shift the all readings to make a space for a new reading at the front
            for (i=FRAM_BUFFER_SIZE-1; i>2; i--)
            {
                FRAMBuffer1[i]=FRAMBuffer1[i-3];
            }
            FRAMBuffer1[0] =0;
            FRAMBuffer1[0] +=2;   //  //increment the time by 2s based on the selected sample # and sampleing rate of the accelerometer
            FRAMBuffer1[1] = (uint8_t)(EnergyEstimation & 0xFF); //mask to get the low byte;
            FRAMBuffer1[2] = (uint8_t)(EnergyEstimation  >> 8 ); // shift to get the high byte
            EnergyEstimation =0;
        }
        
        
        else
        {
            
            FRAMBuffer1[0] +=2;   //  //increment the time by 2s based on the selected sample # and sampleing rate of the accelerometer
            FRAMBuffer1[1] = (uint8_t)(EnergyEstimation & 0xFF); //mask to get the low byte;
            FRAMBuffer1[2] = (uint8_t)(EnergyEstimation  >> 8 ); // shift to get the high byte
        }
         
       
        newReading =1;
        GT_Counter +=1;                                // increment the globle counter
//        P3OUT &=~ BIT7;                 // set P3.7 low for debugging
        
    
        if ( (P2IN & BIT7) && newReading ) //  if the radio capacitor is charged..  and a new reading stored in FRAM
        {
            
            //loading some info to TXbuffer
            TX_buffer[0]= DeviceID;
            TX_buffer[1]= (uint8_t)(GT_Counter & 0xFF); //mask to get the low byte
            TX_buffer[2]= (uint8_t)(GT_Counter  >> 8 ); // shift to get the high byte
            //loading FRAM contents to TXbuffer
            for (i=0; i<FRAM_BUFFER_SIZE; i++)
            {
                TX_buffer[i+3] = FRAMBuffer1[i];
                
            }
            
        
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
            newReading = 0;
            for (i=FRAM_BUFFER_SIZE-1; i>2; i--)
            {
                FRAMBuffer1[i]=FRAMBuffer1[i-3];
            }
            
            FRAMBuffer1[0] =0;   //  reset
            FRAMBuffer1[1] =0; //reset
            FRAMBuffer1[2] = 0;   //reset
            EnergyEstimation =0;
        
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
    P1REN = 0b00100101; // 3- enable pullup/down =1 , disable pullup/down = 0
    
    P2DIR = 0b00000000;
    P2OUT = 0b00000000;
    P2REN = 0b01111110;
    
    P3DIR = 0b00000000;
    P3OUT = 0b00000000;
    P3REN = 0b00001111;  //set pull down for P3.7 if not used for debugging
    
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
    PJREN = 0b11111001;
    
}
////////////////////////////
void ADC12_config()
{
    // Note that  ADC12CTL0 ,  ADC12CTL1 and ADC12MCTL0 Can be modified only when ADC12ENC = 0.
                   
    ADC12CTL0 &= ~ADC12ENC;  //disable ADC conversion
    ADC12CTL0 &= ~ADC12ON;
    ADC12CTL0 = ADC12SHT0_2 | ADC12ON;      //  Set ADC12SHT0 (select the number of cycles that you determined) ADC12SHT0_2-> sample-and-hold time=16 cycles, ADC12ON-> ADC enable
    ADC12CTL1 = ADC12SHP;                   // Source clock is sample timer
    ADC12CTL2 |= ADC12RES_2;                // ADC12RES_2->12-bit conversion results
    ADC12MCTL0 |= ADC12INCH_3 ;              // ADC12INCH_3-> select A3
    ADC12IER0 |= ADC12IE0;           // Enable ADC conv complete interrupt , when ADC12IE0 is used the conversion result will saved At ADC12MEM10
    
}
/////////////////////////////
void Time_ADC_pins_config()
{
    // Configure P1.3 for ADC to read data from Time_ADC
    P1SEL1 |= BIT3;
    P1SEL0 |= BIT3;
}

///////////////////////////////////////////
void ACCEL_SPI_config(){

   //note in this MCU orders of the pin config and the mudule config matters. if the pins configured first then then the SPI module, SPI not going to work :(
    
    // setup UCA1
    
    UCA1CTLW0 |= UCSWRST;  // UCSWRST= Put USCI in reset mode,
    UCA1CTLW0 |=  UCSSEL_2; // UCSSEL_2 = source USCI clock from SMCLK
    UCA1CTLW0 |= UCCKPH | UCMSB | UCMST | UCSYNC; //UCCKPH = SPI MODE 0(CPOL=0 CPHA=0) , UCMSB= MSB,   UCMST= master mode
    
    //The recommended SPI clock speeds for ADXL362 are 1 MHz to 8 MHz
    UCA1BR0 = 0x02; //SMCLK = 8 MHZ divide by 2 to get 4 MHz
    UCA1BR1 = 0;
    
    //setup ACCEL_CS
    // important to set PxOUT before setting PxDIR for CS in SPI communication
    PJOUT |= BIT2;
    PJDIR |= BIT2; // set cs as output
    /* Set pins to SPI mode. from data sheet "pin1 and pin2 functions" */
    // P3.4-> UCA1SIMO
    P3SEL1 &= ~ BIT4;
    P3SEL0 |= BIT4;
    //P3.5-> UCA1SOMI
    P3SEL1 &= ~  BIT5 ;
    P3SEL0 |= BIT5;
    //P3.6-> UCA1CLK
    P3SEL1 &= ~ BIT6 ;
    P3SEL0 |=  BIT6 ;
    
  
    
}
void ACCEL_Pins_config()
{
    // P3.4, P3.5, P3.6 , PJ.2 as input
    P3DIR &= ~BIT4; //MOSI
    P3DIR &= ~ BIT5; //MISO
    P3DIR &= ~BIT6; // SCLK
    PJDIR &= ~BIT2 ;  // CS
}

void ACCEL_SPI_ON()
{
    UCA1CTLW0 &= ~UCSWRST; // release UCA1 for operation
}

void ACCEL_SPI_OFF()
{
    UCA1CTLW0 |= UCSWRST;  // UCSWRST= Put USCI in reset mode,
}
/////////////////////////////
void ACCEL_DATA_pinINT_config(){
    
    // configure P1.1 as port interrupt
    P1DIR &= ~BIT1; // P1.1 as input
    P1OUT  &= ~ BIT1;                    // Configure P1.1 as pulled-down
    P1REN  &= ~ BIT1;                   // P1.1  pull-dwon register enable
    P1IES  &= ~ BIT1;                  // P1IES-> Port 1 Interrupt Edge Select Register , lo/Hi edge
    P1IFG &= ~BIT1;                   // cleared P3IFG-> Port 1 Interrupt Flag Register
    P1IE |= BIT1;                    //P1IE-> Port 1 Interrupt Enable Register,  P1.1 interrupt enabled
}

/////////////////////////////////////////

uint8_t spi_send(const uint8_t _data)
{
    
    /* Wait for previous tx to complete. */
    while (!(UCA1IFG & UCTXIFG));
    
    /* Setting TXBUF clears the TXIFG flag. */
    UCA1TXBUF = _data;
    
    /* Wait for a rx character? */
    while (!(UCA1IFG & UCRXIFG));
    
    /* Reading clears RXIFG flag. */
    return UCA1RXBUF;
    
}


////////////////////////////////////////////
void ADXL362setupFIFOandInterrupts(uint8_t FIFOsize){
    
    // Read the current control register value
    //uint8_t ctrlreg = ADXL362SPIreadOneRegister(FIFO_CONTROL_REGISTER);
    
    // Store the FIFOsize for later use in error checking
    FIFO_length = FIFOsize;
    if((3*FIFOsize) > 512)return; // Can only store 3*170 = 512 (X,Y,Z) samples.
    
    // Put the FIFO in Stream Mode and store  and don't store temperature in FIFO
    // May need to set FIFO size top bit in FIFO_CONTROL_REGISTER
    ADXL362SPIwriteOneRegister(FIFO_CONTROL_REGISTER, 0b11111010);
    //ADXL362SPIwriteOneRegister(FIFO_CONTROL_REGISTER, (ctrlreg & 0b11110000) | 0b11111010); //  bit0 and bit 1 = 10 FIFO Stream mode, bit2 = 0 don't Store Temperature Data to FIFO,
    // bit3 = 1 Above Half. This bit is the MSB of the FIFO_SAMPLES register, allowing FIFO samples a range of 0 to 511.
    
    // Configure the number of samples to read into the FIFO before the
    // interrupt is triggered.  Note, if you want more than 255 samples
    // you need to set the appropriate bit in the FIFO_CONTROL register.
    // FIFO max size is 511.  We're storing (X,Y,Z) so we need to
    // multiply the FIFO size specified in samples by 3.
    ADXL362SPIwriteOneRegister(FIFO_SAMPLES_REGISTER, 3*FIFOsize);
    
    // Verify registers were properly written for debugging
//    ctrlreg = ADXL362SPIreadOneRegister(FIFO_CONTROL_REGISTER);
//    ADXL362SPIreadOneRegister(FIFO_SAMPLES_REGISTER);
    
    // Set up the sample rate and g range in the filter control register.
    // Top most 2 bits 7-6: 00=2g, 01=4g, 1X=8g
    // bit 5 = reserved
    // bit 4 = 0 = Disable "halved bandwidth" or else the data will be smoothed. , 1 = enable "halved bandwidth"
    // bit 3 = 0 = don't require external interrupt to trigger sample
    // bit 2-0 =
    //            000 12.5 Hz
    //            001 25 Hz
    //            010 50 Hz
    //            011 100 Hz (reset default)
    //            100 200 Hz
    //            101…111 400 Hz
    //    I set it to 12.5 Hz for now.
    ADXL362SPIwriteOneRegister(FILTER_CONTROL_REGISTER, 0b00000000);
    //ADXL362SPIreadOneRegister(FILTER_CONTROL_REGISTER);
    
    // Set up the INT1 interrupt to trigger when the FIFO reaches FIFOsize
    // This is known as the "FIFO watermark interrupt"
    // Setting bit 7 (MSB) to: zero means the generated interrupt will
    // set the INT1 pin high, to one: means the generated interrupt will
    // set the INT1 pin low.  All other interrupts are currently
    // disabled.
    
    ADXL362SPIwriteOneRegister(INTMAP1_REGISTER, 0b00000100);
    //ADXL362SPIreadOneRegister(INTMAP1_REGISTER);

} // End of ADXL362setupFIFOandInterrupts()...


///////////////////////
void ADXL362readFIFO(int16_t FIFOarray[], uint8_t numberOfSamples){
    
    uint8_t regValueL = 0;
    uint8_t regValueH = 0;
    uint16_t it;
    uint16_t size = numberOfSamples*3;
    uint8_t  RX_Buffer[size];
    // Simple error checks.
    if(FIFOarray == 0x0000)
    {   //configure LED2
        
        return;  // An array must be passed.
    }
    
    
    if(numberOfSamples > FIFO_length)return;  // Can't read more than FIFO size.
    
    // Read all the data.  We want the full 12 bit resolution so we need to
    // read two bytes for each value.
    // This read also automatically clears the FIFO watermark interrupt.
    ACCEL_SPI_ON();
    PJOUT &= ~BIT2; // Start transmission
    __delay_cycles(1);      // ~120 ns based on clock speed 8MHz.  (minimum delay requied for accel is  100 ns)
   
    SPItransfer(0x0D);  // Send the FIFO read command
    // Each sample consists of (X,Y,Z) so need to read (3 x numberOfSamples) int16 values.
    
//    DMA_SPIburstRead (RX_Buffer, size);
    
    for(it=0; it<(numberOfSamples*3); it++)
    {
        
        // Chip immediately responds with data
        // First low byte, then high byte.  The high byte has additional
        // information that we're ignoring for now.  That info could be
        // used for error checking if we find transfer is not reliable.
        // The values are 12 bit and follow the order (X,Y,Z)
        // As we read data two bytes at a time, space is freed on the stack.
        // Must be read two bytes at a time or FIFO space will be reused before
        // the second byte can be read.
  
        regValueL = SPItransfer(0x00); // Send a dummy value to read the next byte.
        regValueH = SPItransfer(0x00); // Send a dummy value to read the next byte.
        
//
         uint16_t sbit = (regValueH & 0b00010000 ? 0xf000 : 0x0000) ;
         FIFOarray[it] = regValueL | ((regValueH & 0b00001111) << 8) |sbit;
        
        //mask off id bits, combine low byte
//        int16_t temp = ((regValueH & 0x3F) << 8) | regValueL;
        // get sign bits, copy into B15, B14, combine
//        FIFOarray[it]= ((temp & 0x3000) << 2) | temp;
        
    }
    ACCEL_SPI_OFF();

    PJOUT |= BIT2; // End transmission
    
    
} // End of ADXL362readFIFO()...


///////////////////////////////////////////
void ADXL362SPIwriteOneRegister(uint8_t regAddress, uint8_t regValue){
    
    PJOUT &= ~BIT2;
    ACCEL_SPI_ON();
    SPItransfer(0x0A);  // write instruction
    ACCEL_SPI_OFF();
    ACCEL_SPI_ON();
    SPItransfer(regAddress);
    ACCEL_SPI_OFF();
    ACCEL_SPI_ON();
    SPItransfer(regValue);
    ACCEL_SPI_OFF();
    PJOUT |= BIT2;
}
////////////////////////////////////////////
uint8_t ADXL362SPIreadOneRegister(uint8_t regAddress){
    uint8_t regValue = 0;
    PJOUT &= ~BIT2;
    ACCEL_SPI_ON();
    SPItransfer(0x0B);  // read instruction
    ACCEL_SPI_OFF();
    ACCEL_SPI_ON();
    SPItransfer(regAddress);
    ACCEL_SPI_OFF();
    ACCEL_SPI_ON();
    regValue = SPItransfer(0x00);
    ACCEL_SPI_OFF();
    PJOUT |= BIT2;
    return regValue;
}

//////////////////////////////
void ADXL362begin() {

    // soft reset
    ADXL362SPIwriteOneRegister(0x1F, 0x52);  // Write to SOFT RESET, "R"
 
    delayMillisec(1); //  0.5 ms delay is required after softreset
}
//////////////////////////////////////////
void ADXL362beginMeasure()
{
    
    uint8_t temp = ADXL362SPIreadOneRegister(0x2D);    // read Reg 2D before modifying for measure mode
    // turn on measurement mode
    uint8_t tempwrite = temp | 0x02 ;            // 0x02= turn on measurement // 0x08 = operates in wake up mode
    ADXL362SPIwriteOneRegister(0x2D, tempwrite); // Write to POWER_CTL_REG, Measurement Mode
//    delayMillisec(1);
    
}
void DMA_SPIburstRead ( uint8_t *pBuffer, uint16_t size){
    
    UCA1IFG &= ~( UCRXIFG| UCTXIFG);
    /* DMA trigger is UART receive for DMA0 */
    DMACTL0 |= DMA0TSEL_14 ; //DMA0TSEL_14 -> UCA1RXIFG as trigger (this is from the datasheet)
    
    /* Source DMA address: receive register.  */
    DMA0SA = (unsigned short) &UCA1RXBUF;  //set the address of UCA1RXBUF register
    /* Destination DMA address: the user data buffer. */
    DMA0DA = (unsigned short) pBuffer;     // the address of the array to save the recived bytes
    /* The size of the block to be transferred */
    DMA0SZ = size;
    /* Configure the DMA0 transfer*/
    DMA0CTL = DMAIE   |                         /* Enable interrupt */
              DMADT_0 |                         /* Single transfer mode. DMAEN is automatically cleared when DMAxSZ transfers have been made*/
              DMASBDB |                         /* DMA transfer: source byte to destination byte */
              DMAEN |                           /* Enable DMA */
              DMADSTINCR_1 |                    /* Increment the destination address by 1*/
              DMASRCINCR_0 ;                     /* Increment the source address by 0*/

    /* Kick off the transfer by sending the the FIFO reading command */
     UCA1TXBUF = 0x0D;
     while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~UCA1IFG;
    UCA1IFG |=  UCA1IFG;
    __bis_SR_register(LPM0_bits | GIE); // Enter LPM0 w/ interrupts // wait till done
    
    
    
}

////////////////////////////////////////////////////////
uint8_t SPItransfer(uint8_t _data)
{
    /* Wait for previous tx to complete. */
    while (!(UCA1IFG & UCTXIFG));
    
    /* Setting TXBUF clears the TXIFG flag. */
    UCA1TXBUF = _data;
    
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    
    /* Reading clears RXIFG flag. */
    return UCA1RXBUF;
}

////////////////////////////////////////
void Clocks_config()
{
    // configure clocks by using Clock System Control Registers (CSCTLx)
    CSCTL0 = CSKEY; // Unlock clock registers
    CSCTL1 = DCOFSEL_6;                       //DCOFSEL_6=  Set DCO to 8MHz , DCOFSEL_0 = Set DCO to 1MHz, DCOFSEL_3 = Set DCO to 4MHz
    CSCTL2 = SELA__VLOCLK | SELS__DCOCLK | SELM__DCOCLK; // SELA__VLOCLK = ACLK Source Select VLOCLK (10-kHz typical frequency),SMCLK = MCLK = DCO (8MHz)
    CSCTL3 = DIVA__1 | DIVS__1 | DIVM__1;     // DIVA_8 = ACLK Source Divider f(ACLK)/1 = 10kHz, DIVS__1= set SMCLK divider to 1 ,  DIVM__1= set MCLK divider to1
    CSCTL4 &= ~VLOOFF; // 0b = VLO(Internal Very-Low-Power Low-Frequency Oscillator) is on // VLO=10-kHz
    CSCTL0_H = 0x00;  // Lock clock registers// Write access is disabled by writing an incorrect password in byte mode to the CSCTL0 upper byte (CSCTL0_H).
}
////////////////////////////////////////
void delayMillisec(unsigned long millis) {
    TA1R = 0;       /* Reset TimerA1 register */
    timerCount = 0; /* Reset count to zero */
    // Start timer from here -------------------------------------------------
    TA1CCTL0 = CCIE;             /* CCR0 interrupt enabled */
    TA1CCR0 = millis*TIMERA0_THRESHOLD; /* 10 steps gives 1ms */
    TA1CTL =
    TASSEL__ACLK | MC__UP | ID__1;  /* ACLK = VLOCLK (10-kHz typical frequency), upmode, dont divide */
    TA1CTL |= TAIE;                     /* Enable TimerA interrupt */
    
    __bis_SR_register(LPM3_bits | GIE); /* switch back to LPM3, enable interrupts */
    
    // Stop timer, it's work is done ------------------------------------------
    TA1CCTL0 = ~CCIE;
    TA1CCR0 = 0;
    TA1CTL = TACLR + MC__STOP;
}



//////////////////////////////////////////////////////////
void Radio_Pins_config()
{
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
/* ISR for Timer A1 used by delayMillis */
void __attribute__((interrupt(TIMER1_A0_VECTOR))) Timer_A1(void) {
    
    __bic_SR_register_on_exit(LPM3_bits | GIE); /* Wake up from LPM3 */
}

///////////////////////////////////////////////////////////////////
//Interrupt service routine for ADC12
void __attribute__ ((interrupt(ADC12_VECTOR))) ADC12_ISR (void)
{
    __bic_SR_register_on_exit(LPM0_bits | GIE); // Exit LPM0 and clear Globle interrupt
    
}

//////////////////////////////////////////////
void __attribute__ ((interrupt(PORT1_VECTOR))) Port_1(void)
{
    P1IFG &=~BIT1;                        // P1.1 IFG cleared
    __bic_SR_register_on_exit(LPM4_bits| GIE);
    
    
}

///////////////////////////////////////////////

////This ISR for DMA and fires when the corresponding DMAxSZ register counts to zero
//void __attribute__ ((interrupt(DMA_VECTOR))) DMA0_ISR(void)
//{
//    if (DMAIV & DMAIV_DMA0IFG)   // since DMA vector is used for multiple channel , check if the interrupt generated by DMA0
//    {
//        DMA0CTL &= ~DMAIFG;                         // Clear DMA0 interrupt flag
//        DMA0CTL &= ~DMAEN;                          //disable DMA0
//        __bic_SR_register_on_exit(LPM0_bits| GIE);
//
//    }
//
//}

