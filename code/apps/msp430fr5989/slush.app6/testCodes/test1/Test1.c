
/* This code is written to test accelerametor power consumption.
 
It runs on msp430fr5989 at 8MHz .
 written by Arwa Alsubhi, Feb, 2021.
 */


#include <msp430fr5989.h>
#include <stdint.h>
#include <stdlib.h>

#define FIFO_CONTROL_REGISTER 0x28
#define FIFO_SAMPLES_REGISTER 0x29
#define FIFO_ENTRIES_REGISTER 0x0c
#define FIFO_MAX_LENGTH  0x200     //512
#define INTMAP1_REGISTER 0x2a
#define FILTER_CONTROL_REGISTER 0x2C
#define TIMERA0_THRESHOLD 10
#define TX_BUFFER_SIZE 12  // 61 is the maximum cc1101 radio PK size
#define FRAM_BUFFER_SIZE 9
#define SAMPLES  0x1A
// 0x1A= 26 , 0x10 = 16 , 0xC=12


//////functions declaration/////////////////
void Ports_config();
void TimerA_config();
void Clocks_config();
void Time_ADC_pins_config();
void ADC12_config();
void Radio_Pins_config();
void ACCEL_SPI_config();
void delayMillisec(unsigned long millis); /* delayMilliss */
void ACCEL_DATA_pinINT_config();
void ADXL362_Init(uint8_t FIFOsize);
void ADXL362readFIFO(uint8_t *FIFOarray, uint8_t numberOfSamples);
void ACCEL_SPI_ON();
void ACCEL_SPI_OFF();
void ACCEL_Pins_config();
void DMA_SPIburstRead ( uint8_t pBuffer [], uint16_t size);

///////////////////persistent variables declaration and initialization ///////////////////////////////////


uint8_t __attribute__((section(".persistent"))) CusTARD[1011] ={255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 248, 244, 240, 236, 232, 228, 224, 221, 217, 214, 211, 207, 204, 201, 198, 195, 192, 189, 186, 183, 180, 178, 175, 172, 170, 167, 165, 163, 160, 158, 156, 154, 151, 149, 147, 145, 143, 141, 139, 137, 135, 134, 132, 130, 128, 127, 125, 123, 122, 120, 119, 117, 116, 114, 113, 111, 110, 108, 107, 106, 104, 103, 102, 101, 99, 98, 97, 96, 95, 94, 92, 91, 90, 89, 88, 87, 86, 85, 84, 83, 82, 81, 80, 79, 79, 78, 77, 76, 75, 74, 73, 73, 72, 71, 70, 70, 69, 68, 67, 67, 66, 65, 64, 64, 63, 62, 62, 61, 61, 60, 59, 59, 58, 58, 57, 56, 56, 55, 55, 54, 54, 53, 53, 52, 52, 51, 51, 50, 50, 49, 49, 48, 48, 47, 47, 46, 46, 46, 45, 45, 44, 44, 43, 43, 43, 42, 42, 41, 41, 41, 40, 40, 40, 39, 39, 39, 38, 38, 38, 37, 37, 37, 36, 36, 36, 35, 35, 35, 34, 34, 34, 34, 33, 33, 33, 32, 32, 32, 32, 31, 31, 31, 31, 30, 30, 30, 30, 29, 29, 29, 29, 28, 28, 28, 28, 28, 27, 27, 27, 27, 26, 26, 26, 26, 26, 25, 25, 25, 25, 25, 25, 24, 24, 24, 24, 24, 23, 23, 23, 23, 23, 23, 22, 22, 22, 22, 22, 22, 21, 21, 21, 21, 21, 21, 20, 20, 20, 20, 20, 20, 20, 19, 19, 19, 19, 19, 19, 19, 19, 18, 18, 18, 18, 18, 18, 18, 18, 17, 17, 17, 17, 17, 17, 17, 17, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

volatile uint16_t __attribute__((section(".persistent"))) EnergyEstimation = 0;
uint8_t __attribute__((section(".persistent"))) T_Counter =0;

 ;
int16_t XValue=0, YValue=0, ZValue=0, Temperature=0 ;


////////////////////////////////////////////////////////////////////////////
int main(void)
{
    ////////////////variables declaration and initialization ////////////////////
    //uint8_t i=0;
    //uint16_t TimeADC=0, EstimatedTime_ins;
    
    uint16_t it;
    uint8_t FIFO_array[(SAMPLES*6)+1];
    WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
    PM5CTL0 &= ~LOCKLPM5;
    Ports_config(); //  setting all unused ports as input with pull down resistors and the used ones as input only
    Clocks_config(); // configure the clocks first in order to configure the TimerA0
  
    
//    P3DIR |= BIT7;                 // set  P3.7 as output for debugging
//    P3OUT |= BIT7;                 // set P3.7 high for debugging
    
    /*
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
     */
    
  
   
    ACCEL_SPI_config();                   //configure SPI module and accelerometer pins for SPI interface
    ADXL362_Init(SAMPLES); //configure ADXL and the FIFO interrupt and size
    ACCEL_Pins_config();
//    P3OUT &=~ BIT7;                 // set P3.7 low for debugging
    ACCEL_DATA_pinINT_config();           // configure accelerometer Data interrupt pin
    for(;;)
    {
        
        
//        T_Counter =0;
        __bis_SR_register(LPM4_bits | GIE); // Enter LPM4 w/ interrupts

        ACCEL_SPI_config();                   //configure SPI module and accelerometer pins for SPI interface
        DMA_SPIburstRead (FIFO_array, SAMPLES*6);
        ACCEL_Pins_config();


//        P3OUT |= BIT7;  //set P3.7 high for debugging
        uint16_t i =6;
        uint16_t FIFOsize= (SAMPLES*6)+1;
        uint16_t Xdif=0, Ydif=0, Zdif=0, sbit;
        int16_t PX =0, PY=0, PZ=0, CX=0,CY=0,CZ=0;
        EnergyEstimation = 0;
        sbit = (FIFO_array[2] & 0b00010000 ? 0xf000 : 0x0000) ;
        PX = FIFO_array[1] | ((FIFO_array[2] & 0b00001111) << 8) |sbit;
        sbit = (FIFO_array[4] & 0b00010000 ? 0xf000 : 0x0000) ;
        PY =   FIFO_array[3] | ((FIFO_array[4] & 0b00001111) << 8) |sbit;
        sbit = (FIFO_array[6] & 0b00010000 ? 0xf000 : 0x0000) ;
        PZ = FIFO_array[5] | ((FIFO_array[6] & 0b00001111) << 8) |sbit;
        while(i < FIFOsize-6)
        {
            sbit = (FIFO_array[i+1] & 0b00010000 ? 0xf000 : 0x0000) ;
            CX = FIFO_array[i] | ((FIFO_array[i+1] & 0b00001111) << 8) |sbit;
            Xdif += abs(CX-PX);
            PX= CX;
         
            sbit = (FIFO_array[i+3] & 0b00010000 ? 0xf000 : 0x0000) ;
            CY = FIFO_array[i+2] | ((FIFO_array[i+3] & 0b00001111) << 8) |sbit;
            Ydif += abs(CY-PY);
            PY=CY;
         
            sbit = (FIFO_array[i+5] & 0b00010000 ? 0xf000 : 0x0000) ;
            CZ = FIFO_array[i+4] | ((FIFO_array[i+5] & 0b00001111) << 8) |sbit;
            Zdif += abs(CZ-PZ);
            PZ=CZ;
            i +=6;
        }
        
        EnergyEstimation +=(Xdif+Ydif+Zdif);
//        P3OUT &=~ BIT7;                 // set P3.7 low for debugging
        
    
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
    P1REN = 0b11110101; // 3- enable pullup/down =1 , disable pullup/down = 0
    
    P2DIR = 0b00000000;
    P2OUT = 0b00000000;
    P2REN = 0b11111110;
    
    P3DIR = 0b00000000;
    P3OUT = 0b00000000;
    P3REN = 0b10001111;  //set pull down for P3.7 if not used for debugging
    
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
    PJREN = 0b11111011;
    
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

   //note in some MCU orders of the pin config and the module config matters. if the pins configured first then then the SPI module, SPI not going to work :(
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
    
    // setup UCA1
    
    UCA1CTLW0 |= UCSWRST;  // UCSWRST= Put USCI in reset mode,
    UCA1CTLW0 |=  UCSSEL_2; // UCSSEL_2 = source USCI clock from SMCLK
    UCA1CTLW0 |= UCCKPH | UCMSB | UCMST | UCSYNC; //UCCKPH = SPI MODE 0(CPOL=0 CPHA=0) , UCMSB= MSB,   UCMST= master mode
    
    //The recommended SPI clock speeds for ADXL362 are 1 MHz to 8 MHz
    UCA1BR0 = 0x02; //SMCLK = 8 MHZ divide by 2 to get 4 MHz
    UCA1BR1 = 0;
    
    UCA1CTLW0 &= ~UCSWRST; // release UCA1 for operation
  
}

void ACCEL_Pins_config(){
    PJDIR  &= ~ BIT2; // set cs as input
    P3DIR  &= ~ BIT4; // set P3.4-> UCA1SIMO as input
    P3DIR  &= ~ BIT5; // set P3.5-> UCA1SOMI as input
    P3DIR  &= ~ BIT6;  // set P3.6-> UCA1CLK as input
    
}


/////////////////////////////
void ACCEL_DATA_pinINT_config(){
    
    // configure P1.1 as port interrupt
    P1DIR &= ~BIT1; // P1.1 as input
    P1IES  &= ~ BIT1;                  // P1IES-> Port 1 Interrupt Edge Select Register , lo/Hi edge
    P1IFG &= ~BIT1;                   // cleared P3IFG-> Port 1 Interrupt Flag Register
    P1IE |= BIT1;                    //P1IE-> Port 1 Interrupt Enable Register,  P1.1 interrupt enabled
}



////////////////////////////////////////////
void ADXL362_Init(uint8_t FIFOsize){

    PJOUT &= ~BIT2; // start transmission by driving CS low
    
    /* 1- Reset */
    UCA1TXBUF = 0x0A;  // write instruction
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = 0x1F;  // register address to write to
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = 0x52;  // register value for SOFT RESET, "R"
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    
    
    PJOUT |= BIT2; // End transmission
//    UCA1CTLW0 |= UCSWRST;  // UCSWRST= Put USCI in reset mode,
    
    delayMillisec(1); //  0.5 ms delay is required after softreset
    
//    UCA1CTLW0 &= ~UCSWRST; // release UCA1 for operation
    PJOUT &= ~BIT2;
  
    /* 2- config FIFO*/
    
    UCA1TXBUF = 0x0A;  // write instruction
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = FIFO_CONTROL_REGISTER;  // register address to write to
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = 0b00001010;  // value to wtite to the register
    /* bit0 and bit 1 = 10 FIFO Stream mode, bit2 = 0 don't Store Temperature Data to FIFO,
    bit3 = 1 Above Half. This bit is the MSB of the FIFO_SAMPLES register, allowing FIFO samples a range of 0 to 511. */
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
       
//    UCA1CTLW0 |= UCSWRST;  // UCSWRST= Put USCI in reset mode,
    PJOUT |= BIT2; // End transmission
   

//    UCA1CTLW0 &= ~UCSWRST; // release UCA1 for operation
    PJOUT &= ~BIT2;
    
     /*Configure the number of samples to read into the FIFO before the
     interrupt is triggered.  Note, if you want more than 255 samples
     you need to set the appropriate bit in the FIFO_CONTROL register.
     FIFO max size is 511.  We're storing (X,Y,Z) so we need to
     multiply the FIFO size specified in samples by 3.
    */
    
    UCA1TXBUF = 0x0A;  // write instruction
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = FIFO_SAMPLES_REGISTER;  // register address to write to
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = (3*FIFOsize);  // value to write to the register
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
//    UCA1CTLW0 |= UCSWRST;  // UCSWRST= Put USCI in reset mode,
    PJOUT |= BIT2; // End transmission
    

//    UCA1CTLW0 &= ~UCSWRST; // release UCA1 for operation
    PJOUT &= ~BIT2;
    
    /*3- Set up  the sample rate*/
    /* Set up the sample rate and g range in the filter control register.
     Top most 2 bits 7-6: 00=2g, 01=4g, 1X=8g
     bit 5 = reserved
     bit 4 = 0 = Disable "halved bandwidth" or else the data will be smoothed. , 1 = enable "halved bandwidth"
     bit 3 = 0 = don't require external interrupt to trigger sample
     bit 2-0 =
                000 12.5 Hz
                001 25 Hz
                010 50 Hz
                011 100 Hz (reset default)
                100 200 Hz
                101…111 400 Hz
        I set it to 12.5 Hz for now.
    */
    
    UCA1TXBUF = 0x0A;  // write instruction
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = FILTER_CONTROL_REGISTER;  // register address to write to
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = 0b00000000;  //  value to write to the register
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
//    UCA1CTLW0 |= UCSWRST;  // UCSWRST= Put USCI in reset mode,
    PJOUT |= BIT2; // End transmission
    
//    UCA1CTLW0 &= ~UCSWRST; // release UCA1 for operation
    PJOUT &= ~BIT2;
    
    /* 4- Setup FIFO Interrupt*/
    
     /*Set up the INT1 interrupt to trigger when the FIFO reaches FIFOsize
     This is known as the "FIFO watermark interrupt"
     Setting bit 7 (MSB) to: zero means the generated interrupt will
     set the INT1 pin high, to one: means the generated interrupt will
     set the INT1 pin low.  All other interrupts are currently
     disabled.
      */
    
    UCA1TXBUF = 0x0A;  // write instruction
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = INTMAP1_REGISTER;  // register address to write to
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = 0b00000100;  //  value to write to the register
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    

//    UCA1CTLW0 |= UCSWRST;  // UCSWRST= Put USCI in reset mode,
    PJOUT |= BIT2; // End transmission
   

//    UCA1CTLW0 &= ~UCSWRST; // release UCA1 for operation
    PJOUT &= ~BIT2;
    
    /*5- put ADXL in measurement mode.*/
    
    UCA1TXBUF = 0x0B; // read instruction
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    
    UCA1TXBUF = 0x2D;  // register address to read from
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = 0x00;  // dummy value to read the register value
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    uint8_t temp = UCA1RXBUF ;
    
   // turn on measurement mode
    uint8_t tempwrite = temp | 0x02 ;            // 0x02= turn on measurement // 0x08 = operates in wake up mode
    
//    UCA1CTLW0 |= UCSWRST;  // UCSWRST= Put USCI in reset mode,
    PJOUT |= BIT2; // End transmission
   

//    UCA1CTLW0 &= ~UCSWRST; // release UCA1 for operation
    PJOUT &= ~BIT2;
    
    UCA1TXBUF = 0x0A;  // write instruction
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = 0x2D;  // register address to write to
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = tempwrite;  //  value to write to the register
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
//    UCA1CTLW0 |= UCSWRST;  // UCSWRST= Put USCI in reset mode,
    PJOUT |= BIT2; // End transmission
   

} // End of ADXL362setupFIFOandInterrupts()...


///////////////////////
void ADXL362readFIFO(uint8_t *FIFO_RX_Buffer, uint8_t numberOfSamples){

    uint16_t it;
    // Read all the data.  We want the full 12 bit resolution so we need to
    // read two bytes for each value.
    // This read also automatically clears the FIFO watermark interrupt.
    

    PJOUT &= ~BIT2; // Start transmission
    
    
//    DMA_SPIburstRead (RX_Buffer, size);
    /* Wait for previous tx to complete. */
    while (!(UCA1IFG & UCTXIFG));
    /* Setting TXBUF clears the TXIFG flag. */
    UCA1TXBUF = 0x0D;// Send the FIFO read command
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~ UCRXIFG;   /*clears RXIFG flag. */
   
    
    for(it=0; it<(numberOfSamples *6); it++)
    {
        /* Wait for previous tx to complete. */
        while (!(UCA1IFG & UCTXIFG));
        /* Setting TXBUF clears the TXIFG flag. */
        UCA1TXBUF = 0x00;// Send a dummy value to read the next byte.
        /* Wait for a rx character? */
        while (!(UCA1IFG &  UCRXIFG ));
        FIFO_RX_Buffer[it]= UCA1RXBUF;
    }
    

    PJOUT |= BIT2; // End transmission
  
    
} // End of ADXL362readFIFO()...


void DMA_SPIburstRead ( uint8_t *RxBuffer, uint16_t size){
    /*config DMA for RX and TX*/
    UCA1IFG &= ~( UCRXIFG + UCTXIFG);
    /* DMA trigger setup */
    DMACTL0 |= DMA0TSEL_16 ; //DMA0TSEL_16 -> UCA1RXIFG as trigger (this is from the datasheet)
    DMACTL0 |= DMA1TSEL_17 ; //DMA1TSEL_17 -> UCA1TXIFG as trigger (this is from the datasheet)
    /* Source DMA0 address: receive register.  */
    __data16_write_addr((unsigned short) &DMA0SA, (unsigned short) &UCA1RXBUF); //set the address of UCB0RXBUF register
    /* Destination DMA0 address: the user data buffer. */
    __data16_write_addr((unsigned short) &DMA0DA, (unsigned short) &RxBuffer);  // the address of the array to save the recived bytes
    /* The size of the block to be transferred */
    DMA0SZ = size+1;
    /* Configure the DMA0 transfer*/
    DMA0CTL = DMAIE   |                         /* Enable interrupt */
              DMAEN   |                             /* Enable DMA0 */
              DMADT_0 |                         /*  DMADT_0 = Single transfer mode DMAEN is automatically cleared when DMAxSZ transfers have been made*/
              DMASBDB |                         /* DMA transfer: source byte to destination byte */
              DMADSTINCR_1 ;                   /* Increment the destination address by 1*/

    /* We depend on the DMA priorities here.  Both triggers occur at
       the same time, since the source is identical.  DMA0 is handled
       first, and retrieves the byte.  DMA1 is triggered next, and
       sends the next byte. */

    /* Source DMA1 address:  the transmit buffer.  */
    __data16_write_addr((unsigned short) &DMA1SA, (unsigned short) &UCA1TXBUF);
    /* Destination DMA1 address: the transmit buffer. */
    __data16_write_addr((unsigned short) &DMA1DA, (unsigned short) &UCA1TXBUF);

    /* The size of the block to be transferred */
    DMA1SZ = size-1;
    /* Configure the DMA transfer*/
    DMA1CTL =
      DMADT_0 |                         /* Single transfer mode */
//      DMALEVEL|                         //  Level sensitive (high level)
      DMASBDB ;                        /* Byte mode */

    ///////////////////////
   
    PJOUT &= ~ BIT2; // start transmission
    /* Kick off the transfer by sending the the FIFO reading command */
     UCA1TXBUF = 0x0D;
    /* Wait for previous tx to complete. */
    while (!(UCA1IFG & UCTXIFG));
    /* Setting TXBUF clears the TXIFG flag. */
    DMA1CTL = DMAEN;                            /* Enable DMA1 */
    UCA1TXBUF = 0x00; // Send a dummy value
    _bis_SR_register(LPM2_bits | GIE); // Enter LPM0 w/ interrupts // wait till done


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

//This ISR for DMA and fires when the corresponding DMAxSZ register counts to zero
void __attribute__ ((interrupt(DMA_VECTOR))) DMA0_ISR(void)
{
    if (DMAIV == DMAIV_DMA0IFG)   // since DMA vector is used for multiple channels , check if the interrupt generated by DMA0
    {                              //DMAIV contains a small integer, not a bit mask
        PJOUT |= BIT2; // End transmission
        DMA0CTL &= ~DMAIFG;                         // Clear DMA0 interrupt flag
        DMA1CTL &= ~DMAIFG;                         // Clear DMA1 interrupt flag
        DMA0CTL &= ~DMAEN;                          //disable DMA0
        DMA1CTL &= ~DMAEN;                          //disable DMA1
        __bic_SR_register_on_exit(LPM2_bits| GIE);

    }

}


