
/* This App is written to evaluate the slush Cap project in term of continuous sensing in real senario.
 This App for sensing human activity using accelerometer every ~5 seconds using TimerA1 and CusTARD. Then write the abs(sum) of the axses to FRAM. When the radio is avilable, sends the whenever there is a new sum.
 
 This App runs on msp430fr5989 at 8MHz .
 This code is written by Arwa Alsubhi, December, 2020.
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
#define TX_BUFFER_SIZE 18  // 61 is the maximum cc1101 radio PK size
#define FRAM_BUFFER_SIZE 15
#define SAMPLES  0x19 // 0x64=100 samples of (x,y,z)  , 0x32 =50 , 0x19=25 , 0xF = 15 , 0x6 =6 , 0xC =12 , 0x4 =4

//////functions declaration/////////////////
void Ports_config();
void Start_TimerA1();
void Clocks_config();
void Time_ADC_pins_config();
void ADC12_config();
void Radio_Pins_config();
void ACCEL_SPI_config();
void BLE_SPI_config();
void ADXL362begin();
void ADXL362beginMeasure();
void ADXL362SPIwriteOneRegister(uint8_t regAddress, uint8_t regValue);
uint8_t ADXL362SPIreadOneRegister(uint8_t regAddress);
void delayMillisec(unsigned long millis); /* delayMilliss */
inline static uint8_t SPItransfer(uint8_t _data);
void ADXL362readXYZTData(int16_t *XData, int16_t *YData, int16_t *ZData, int16_t *Temperature);
void ACCEL_Pins_config();
void Stop_TimerA1();
void ACCEL_SPI_ON();
void ACCEL_SPI_OFF();
///////////////////persistent variables declaration and initialization ///////////////////////////////////

uint8_t __attribute__((persistent)) FRAMBuffer1[FRAM_BUFFER_SIZE]={0}; // set the size of  FRAM buffer as the TX radio buffer

uint8_t __attribute__((persistent)) CusTARD[1011] ={255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 248, 244, 240, 236, 232, 228, 224, 221, 217, 214, 211, 207, 204, 201, 198, 195, 192, 189, 186, 183, 180, 178, 175, 172, 170, 167, 165, 163, 160, 158, 156, 154, 151, 149, 147, 145, 143, 141, 139, 137, 135, 134, 132, 130, 128, 127, 125, 123, 122, 120, 119, 117, 116, 114, 113, 111, 110, 108, 107, 106, 104, 103, 102, 101, 99, 98, 97, 96, 95, 94, 92, 91, 90, 89, 88, 87, 86, 85, 84, 83, 82, 81, 80, 79, 79, 78, 77, 76, 75, 74, 73, 73, 72, 71, 70, 70, 69, 68, 67, 67, 66, 65, 64, 64, 63, 62, 62, 61, 61, 60, 59, 59, 58, 58, 57, 56, 56, 55, 55, 54, 54, 53, 53, 52, 52, 51, 51, 50, 50, 49, 49, 48, 48, 47, 47, 46, 46, 46, 45, 45, 44, 44, 43, 43, 43, 42, 42, 41, 41, 41, 40, 40, 40, 39, 39, 39, 38, 38, 38, 37, 37, 37, 36, 36, 36, 35, 35, 35, 34, 34, 34, 34, 33, 33, 33, 32, 32, 32, 32, 31, 31, 31, 31, 30, 30, 30, 30, 29, 29, 29, 29, 28, 28, 28, 28, 28, 27, 27, 27, 27, 26, 26, 26, 26, 26, 25, 25, 25, 25, 25, 25, 24, 24, 24, 24, 24, 23, 23, 23, 23, 23, 23, 22, 22, 22, 22, 22, 22, 21, 21, 21, 21, 21, 21, 20, 20, 20, 20, 20, 20, 20, 19, 19, 19, 19, 19, 19, 19, 19, 18, 18, 18, 18, 18, 18, 18, 18, 17, 17, 17, 17, 17, 17, 17, 17, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

volatile uint16_t __attribute__((persistent)) EnergyEstimation = 0;
uint8_t __attribute__((persistent)) T_Counter =0;
uint16_t __attribute__((persistent)) GT_Counter =0;
uint8_t FIFO_length ;
int16_t XValue=0, YValue=0, ZValue=0, Temperature=0 ;
volatile unsigned long timerCount = 0;         /* TimerA0 counter in ms */
volatile uint8_t newReading =0;
////////////////////////////////////////////////////////////////////////////
int main(void)
{
    ////////////////variables declaration and initialization ////////////////////
    uint8_t i=0;
    uint8_t TX_buffer[TX_BUFFER_SIZE] = {0};
    uint16_t ADCvalue=0;
    uint16_t TimeADC=0,EstimatedTime_ins = 0;
    int32_t temp= 0;
    uint8_t DeviceID = 77; //77 = smallCap , 88 = slushCap ,99 = largeCap
    uint8_t newReading =0;
    
    WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
    PM5CTL0 &= ~LOCKLPM5;
    Ports_config(); //  setting all unused ports as input with pull down resistors and the used ones as input only
    PJDIR |= BIT1;                 // set accelerometer Gate PJ.1 as output
    //turn off the accelerometer gate by driving the gate low to discharge the bypass capcitor to recover brownout state. Or use a hardware sulotion by using switch with discharging feature . see figure 47 in the ADXL362 datasheet.
    PJOUT &= ~BIT1;
    Clocks_config(); // configure the clocks first in order to configure the TimerA0
    ADC12_config(); // configure ADC12
    
    //////////////////////////////////////////////////
    // get Time ADC reading
    Time_ADC_pins_config();
    // Note that  ADC12CTL0 ,  ADC12CTL1 and ADC12MCTL0 Can be modified only when ADC12ENC = 0.
    ADC12CTL0 &= ~ADC12ENC;                  //disable ADC conversion
    ADC12MCTL0 |= ADC12INCH_3 ;              // ADC12INCH_3-> select A3
    ADC12CTL0 |= ADC12SC| ADC12ENC;
    while(ADC12CTL1 & ADC12BUSY)
    {
        _bis_SR_register(LPM0_bits | GIE);     // LPM0, ADC12_ISR will force exit
    }
    TimeADC = ADC12MEM0;                      // Save MEM0 value
    ADC12CTL0 &= ~ADC12ENC;                  //disable ADC conversion
    ADC12MCTL0 &= ~ADC12INCH_3 ;       // deselct A3
    P1DIR &=~ BIT3;                // set Time_ADC as input to conserve power
    ////check for the high edge case
    if (TimeADC>1010)
    {
        EstimatedTime_ins =0;
    }
    ///Ues CusTARD look up table to get the time relates to the TimeKeeper ADC reading
    else
    {
        EstimatedTime_ins = CusTARD[TimeADC];
    }
    
    //add the estimated time off counter to the value in FRAM. each second counted by 2. TimerA1 fires each 0.5s
    T_Counter += (EstimatedTime_ins *2);
    
    
    
    P5DIR |= BIT0;                 // set Radio Gate(P5.0) as output
    P2DIR &=~BIT7;                 // set Radio_INT P2.7 as input
    P2DIR |= BIT0; // set Time_Charge(P2.0) as output
//    P3DIR |= BIT7;                 // set P3.7 as output for debugging
    
    
    
    ACCEL_SPI_config(); //configure accelerometer spi
    PJOUT |=BIT1;
    delayMillisec(5); //wait ~5 ms where accelerometer takes to turn on
    ADXL362begin();
    ADXL362beginMeasure();
    ACCEL_Pins_config();   // configure all SPI pins of the accelerometer as
    P2OUT |=BIT0; //start to charge the time keeper cap by driving Time charge pin high
    
 
//    Start_TimerA1();
    
    for(;;)
    {
        
        
        __bis_SR_register(LPM3_bits | GIE); // Enter LPM4 w/ interrupts
        /*
        Stop_TimerA1();
//        P3OUT |=BIT7;  //drive P3.7 high for debugging
        ACCEL_SPI_config(); //configure accelerometer spi
        ADXL362readXYZTData(&XValue, &YValue, &ZValue, &Temperature);
        ACCEL_Pins_config();   // configure all SPI pins of the accelerometer as input to save power
        P3OUT &= ~BIT7; // drive P3.7 low for debugging
        EnergyEstimation = abs(XValue+YValue+ZValue);
        
          
        
        //shift the reading to get the new reading at the front
        for (i=FRAM_BUFFER_SIZE-1; i>2; i--)
        {
            FRAMBuffer1[i]=FRAMBuffer1[i-3];
        }
        //        // write current reading to FRAM
        FRAMBuffer1[0] = (uint8_t)(T_Counter/10);
        FRAMBuffer1[1] = (uint8_t)(EnergyEstimation & 0xFF); //mask to get the low byte;
        FRAMBuffer1[2] = (uint8_t)(EnergyEstimation  >> 8 ); // shift to get the high byte
        newReading =1;
        GT_Counter +=1;                                // increment the globle counter
        T_Counter =0;
        
        //
        if ( (P2IN & BIT7) && newReading ) //  if the radio capacitor is charged..  and a new reading stored in FRAM
        {
            //loading some info to TXbuffer
            TX_buffer[0]= DeviceID;
            //            TX_buffer[1]= NumSamples;
            TX_buffer[1]= (uint8_t)(GT_Counter & 0xFF); //mask to get the low byte
            TX_buffer[2]= (uint8_t)(GT_Counter  >> 8 ); // shift to get the high byte
            //loading FRAM contents to TXbuffer
            for (i=0; i<FRAM_BUFFER_SIZE; i++)
            {
                TX_buffer[i+3] = FRAMBuffer1[i];
                
            }
            
            
            //__delay_cycles(20000); // wait 3ms to avoid collision with other node
            //turn on the radio by driving the gate high
            P5OUT |=BIT0;
            delayMillisec(1);
            //Radio startup
            Init();
            SetDataRate(4); // Needs to be the same in Tx and Rx
            SetLogicalChannel(10); //  0Needs to be the same in Tx and Rx
            SetTxPower(4); // where 0 is the maximum and 7 is the minimum
            delayMillisec(1);
            SendData(TX_buffer, TX_BUFFER_SIZE);
            //turn off the radio by driving the gate low
            P5OUT &= ~BIT0;
            // configure all SPI pins of the Radio as input to save power
            Radio_Pins_config();
            newReading = 0;
        }//end radio gate checking
        
        Start_TimerA1();
        */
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
    P1REN = 0b00100111; // 3- enable pullup/down =1 , disable pullup/down = 0
    
    P2DIR = 0b00000000;
    P2OUT = 0b00000000;
    P2REN = 0b01111110;
    
    P3DIR = 0b00000000;
    P3OUT = 0b00000000;
    P3REN = 0b10001111;  //set pull down for P3.7 if not used for debugging
    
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
    ADC12CTL0 = ADC12SHT0_2 | ADC12ON;      //  Set ADC12SHT0 (select the number of cycles that you determined) ADC12SHT0_2-> sample-and-hold time=16 cycles, ADC12ON-> ADC enable
    ADC12CTL1 = ADC12SHP;                   // Source clock is sample timer
    ADC12CTL2 |= ADC12RES_2;                // ADC12RES_2->12-bit conversion results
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
void ACCEL_SPI_ON()
{
    UCA1CTLW0 &= ~UCSWRST; // release UCA1 for operation
}

void ACCEL_SPI_OFF()
{
    UCA1CTLW0 |= UCSWRST;  // UCSWRST= Put USCI in reset mode,
}
///////////////////////////////////
void ACCEL_Pins_config()
{
    // P3.4, P3.5, P3.6 , PJ.2 as input
    P3DIR &= ~BIT4; //MOSI
    P3DIR &= ~ BIT5; //MISO
    P3DIR &= ~BIT6; // SCLK
    PJDIR &= ~BIT2 ;  // CS
}


/////////////////////////////////////////

uint8_t spi_send(const uint8_t _data)
{
    /* Wait for previous tx to complete. */
    while (!(UCA1IFG & UCTXIFG))
        ;
    
    /* Setting TXBUF clears the TXIFG flag. */
    UCA1TXBUF = _data;
    
    /* Wait for a rx character? */
    while (!(UCA1IFG & UCRXIFG))
        ;
    
    /* Reading clears RXIFG flag. */
    return UCA1RXBUF;
    
}
//////////////////////////
void ADXL362readXYZTData(int16_t *XData, int16_t *YData, int16_t *ZData, int16_t *Temperature){
    // burst SPI read
    // A burst read of all three axis is required to guarantee all measurements correspond to same sample time
    PJOUT &= ~BIT2;
    ACCEL_SPI_ON();
    SPItransfer(0x0B);  // read instruction

    SPItransfer(0x0E);  // Start at XData Reg

    *XData = SPItransfer(0x00);

    *XData = *XData + (SPItransfer(0x00) << 8);

    *YData = SPItransfer(0x00);

    *YData = *YData + (SPItransfer(0x00) << 8);

    *ZData = SPItransfer(0x00);

    *ZData = *ZData + (SPItransfer(0x00) << 8);

    *Temperature = SPItransfer(0x00);

    *Temperature = *Temperature + (SPItransfer(0x00) << 8);
    ACCEL_SPI_OFF();
    PJOUT |= BIT2;
    
}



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
///////////////////////////
void ADXL362begin() {
    // soft reset
    ADXL362SPIwriteOneRegister(0x1F, 0x52);  // Write to SOFT RESET, "R"
    delayMillisec(1);
  
}
//////////////////////////////////////////
void ADXL362beginMeasure()
{
    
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
    //    I set it to 50 Hz for now.
    ADXL362SPIwriteOneRegister(FILTER_CONTROL_REGISTER, 0b00000011);
    uint8_t temp = ADXL362SPIreadOneRegister(0x2D);    // read Reg 2D before modifying for measure mode
    
    // turn on measurement mode
    uint8_t tempwrite = temp | 0x02 ;            // 0x02= turn on measurement // 0x08 = operates in wake up mode
    ADXL362SPIwriteOneRegister(0x2D, tempwrite); // Write to POWER_CTL_REG, Measurement Mode
 
//    delayMillisec(2);
}

////////////////////////////////////////////////////////
uint8_t SPItransfer(uint8_t _data)
{
    /* Wait for previous tx to complete. */
    while (!(UCA1IFG & UCTXIFG))
        ;
    
    /* Setting TXBUF clears the TXIFG flag. */
    UCA1TXBUF = _data;
    
    /* Wait for a rx character? */
    while (!(UCA1IFG & UCRXIFG))
        ;
    
    /* Reading clears RXIFG flag. */
    return UCA1RXBUF;
}

////////////////////////////////////////
void Clocks_config()
{
    // configure clocks by using Clock System Control Registers (CSCTLx)
    CSCTL0 = CSKEY; // Unlock clock registers
    CSCTL1 = DCOFSEL_6;                       //DCOFSEL_6=  Set DCO to 8MHz , DCOFSEL_0 = Set DCO to 1MHz, DCOFSEL_3 = Set DCO to 4MHz
    CSCTL2 = SELA__VLOCLK | SELS__DCOCLK | SELM__DCOCLK; // SELA__VLOCLK = ACLK Source Select VLOCLK (10-kHz typical frequency),SMCLK = MCLK = DCO (1MHz)
    CSCTL3 = DIVA__8 | DIVS__1 | DIVM__1;     // DIVA_8 = ACLK Source Divider f(ACLK)/8 = 10kHz/8 = 1.25kHz/s = 1250 Hz/s, DIVS__1= set SMCLK divider to 1 ,  DIVM__1= set MCLK divider to1
    CSCTL4 &= ~VLOOFF; // 0b = VLO(Internal Very-Low-Power Low-Frequency Oscillator) is on // VLO=10-kHz
    CSCTL0_H = 0x00;  // Lock clock registers// Write access is disabled by writing an incorrect password in byte mode to the CSCTL0 upper byte (CSCTL0_H).
}
////////////////////////////////////////
void delayMillisec(unsigned long millis) {
    TA0R = 0;       /* Reset TimerA0 register */
    // Start timer from here -------------------------------------------------
    TA0CCTL0 = CCIE;             /* CCR0 interrupt enabled */
    TA0CCR0 = millis * TIMERA0_THRESHOLD; /* 10 steps gives 1ms */
    TA0CTL =
    TASSEL__ACLK | MC__UP | ID__1;  /* ACLK = VLOCLK (10-kHz typical frequency), upmode, dont divide */
    TA0CTL |= TAIE;                     /* Enable TimerA interrupt */
    __bis_SR_register(LPM3_bits|GIE); /* Go to sleep and enable interrupts */

    // Stop timer, it's work is done ------------------------------------------
    TA0CCTL0 = ~CCIE;
    TA0CCR0 = 0;
    TA0CTL = TACLR + MC__STOP;
}
/////////////////////////////
void Start_TimerA1()
{
    
    // Configure TimerA1 and its interrupt
    TA1R = 0;        // reset the counter
    TA1CTL = TASSEL__ACLK | MC__UP | ID__2; //TA0CTL-> Timer A1 Control Registers, TASSEL__ACLK-> Timer A clock source select 1 =ACLK, MC__UP-> Timer counts up to the value in  TAxCCR0 and count down to 0,
    //  ID__2 -> clock divider by 2, 1250 Hz/2= 625 Hz/s
    TA1CCR0 = 292; //  0.5s, TA1CCR0 (Timer A0 Capture Compare Register 0)-> 16-bit counter should not exced 65536 = 2^16 , since the clock is 625 Hz/s and the timer count mode is up 625 gives 1 seconds
    // note that VLOCLK is not Very accurate. you can test that by toggling a pin in the loop and use the scope to watch that pin to know the exact time for the timer
    TA1CCTL0 = CCIE;          //set TA0CCTL0->Timer_A0 Capture/Compare Control 0 Register to CCIE-> Capture/compare interrupt enable
    TA1CTL |=TAIE; // TAIE-> Timer_A1 interrupt enable. This bit enables the TAIFG interrupt request, 0b = Interrupt disabled, 1b = Interrupt enabled
    
}
void Stop_TimerA1(){
    
    // Stop timer, it's work is done ------------------------------------------
    TA1CCTL0 = ~CCIE;
    TA1CCR0 = 0;
    TA1CTL = TACLR | MC__STOP;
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
/* ISR for Timer A0 used by delayMillis */
void __attribute__((interrupt(TIMER0_A0_VECTOR))) Timer_A0(void) {
    
       __bic_SR_register_on_exit(LPM3_bits|GIE); /* Wake up from LPM3 */
}

///////////////////////////////////////////////////////////////////
//Interrupt service routine for ADC12
void __attribute__ ((interrupt(ADC12_VECTOR))) ADC12_ISR (void)
{
    __bic_SR_register_on_exit(LPM0_bits|GIE); // Exit LPM0 and clear Globle interrupt
    
}

//////////////////////////////////////////////

//Interrupt service routine for Timer_A1 to wake up from LPM3
void __attribute__ ((interrupt(TIMER1_A0_VECTOR))) Timer_A1(void)
{
    TA1CTL |= TACLR; // TACLR-> to clear TAR(Timer A1 Register), the clock divider logic (the divider setting remains unchanged), and the count direction
    TA1CTL &= ~TAIFG; // TAIFG-> Timer_A1 interrupt flag, 0b = No interrupt pending
    
    T_Counter +=1;
    if(T_Counter>=10)
    {
        __bic_SR_register_on_exit(LPM3_bits|GIE); //  Exit LPM3 and clear Globle interrupt
    }
    
}

