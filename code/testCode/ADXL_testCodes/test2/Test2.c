
/* This code is written to test accelerametor power consumption.
 
It runs on msp430fr5989 at 8MHz .
 written by Arwa Alsubhi, Feb, 2021.
 */


#include <msp430fr5989.h>
#include <stdint.h>
#include <stdlib.h>

#define POWER_CONTROL_REGISTER 0x2D
#define FILTER_CONTROL_REGISTER 0x2C
#define SOFT_RESET_REGISTER  0x1F
#define WR_SPI  0x0A
#define RD_SPI  0x0B
#define XDATA_REGISTER  0x08
#define YDATA_REGISTER  0x09
#define ZDATA_REGISTER  0x0A
#define TIMERA0_THRESHOLD 10
#define TX_BUFFER_SIZE 12  // 61 is the maximum cc1101 radio PK size
#define FRAM_BUFFER_SIZE 9




//////functions declaration/////////////////
void Ports_config();
void Clocks_config();
void Time_ADC_pins_config();
void ADC12_config();
void Start_TimerA1();
void Radio_Pins_config();
void ACCEL_SPI_config();
void ADXL362_Init();
void ADXL362_standby();
void ADXL362_Read8bitsXYZ(int8_t* x, int8_t* y, int8_t* z);
void ADXL362_beginMeasurement();
void ACCEL_Pins_config();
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
    uint8_t i=0;
    //uint16_t TimeADC=0, EstimatedTime_ins;
    
    int8_t x8 = 0;
    int8_t y8 = 0;
    int8_t z8 = 0;
    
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
    ADXL362_Init(); //configure ADXL and the FIFO interrupt and size
    ADXL362_beginMeasurement(); // put ADXL in mesurment mode
    ACCEL_Pins_config();
//    P3OUT &=~ BIT7;                 // set P3.7 low for debugging
    Start_TimerA1();
    for(;;)
    {
        
        
        __bis_SR_register(LPM3_bits | GIE); // Enter LPM4 w/ interrupts
//        P3OUT |= BIT7;  //set P3.7 high for debugging
        ACCEL_SPI_config();                   //configure SPI module and accelerometer pins for SPI interface
        for(i=0; i<6; i++){ //get 6 samples
            
            ADXL362_Read8bitsXYZ(&x8, &y8, &z8);
            EnergyEstimation +=abs(x8+y8+z8);
        }

        ACCEL_Pins_config();
//
//        T_Counter =0;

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
    P1REN = 0b11110111; // 3- enable pullup/down =1 , disable pullup/down = 0
    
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


////////////////////////////////////////////
void ADXL362_Init(){

    PJOUT &= ~BIT2; // start transmission by driving CS low
    
    /* 1- Reset */
    UCA1TXBUF = WR_SPI;  // write instruction
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = SOFT_RESET_REGISTER;  // register address to write to
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = 0x52;  // register value for SOFT RESET, "R"
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    
    
    PJOUT |= BIT2; // End transmission

    
   __delay_cycles(5000); //  0.5 ms delay is required after softreset
    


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
        I set it to 50 Hz for now.
    */
    
    UCA1TXBUF = WR_SPI;  // write instruction
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = FILTER_CONTROL_REGISTER;  // register address to write to
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = 0b00000010;  //  value to write to the register
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    PJOUT |= BIT2; // End transmission
    

}

void ADXL362_beginMeasurement(){
    
    
    /*put ADXL in measurement mode.*/


    PJOUT &= ~BIT2;
    
    UCA1TXBUF = WR_SPI;  // write instruction
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = POWER_CONTROL_REGISTER;  // register address to write to
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = 0x02;  //  value to write to the register  0x02= turn on measurement
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;

    PJOUT |= BIT2; // End transmission
   
    
    
}



void ADXL362_standby(){
    
    
    /*put ADXL in standby mode.*/


    PJOUT &= ~BIT2;
    
    UCA1TXBUF = WR_SPI;  // write instruction
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = POWER_CONTROL_REGISTER;  // register address to write to
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = 0x00;  //  value to write to the register  turn on standby mode
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;

    PJOUT |= BIT2; // End transmission
   
    
    
}

void ADXL362_Read8bitsXYZ(int8_t* x, int8_t* y, int8_t* z){
    
    
    PJOUT &= ~BIT2;
    
    UCA1TXBUF = RD_SPI;  // read instruction
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    UCA1TXBUF = XDATA_REGISTER;  // register address to start reading from
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    UCA1IFG &= ~  UCRXIFG ;
    
    /* Wait for previous tx to complete. */
    while (!(UCA1IFG & UCTXIFG))
        ;
    
    UCA1TXBUF = 0x00;  //  dummy value to get x value
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    *x= UCA1RXBUF;

    /* Wait for previous tx to complete. */
    while (!(UCA1IFG & UCTXIFG))
        ;
    
    UCA1TXBUF = 0x00;  //  dummy value to get y value
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    *y= UCA1RXBUF;
    
    /* Wait for previous tx to complete. */
    while (!(UCA1IFG & UCTXIFG))
        ;
    UCA1TXBUF = 0x00;  //  get z value
    /* Wait for a rx character? */
    while (!(UCA1IFG &  UCRXIFG ));
    *z= UCA1RXBUF;

    PJOUT |= BIT2; // End transmission
    
    
    
    
    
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

////////////////////////////////////////////////////////////

// for Interrupt service routine, don't use #pragma, it does not work with GNU compiler (gcc). it works only with TI compiler.
// use  "__attribute__" instead


///////////////////////////////////////////////////////////////////////////

//Interrupt service routine for Timer_A1 to wake up from LPM3
void __attribute__ ((interrupt(TIMER1_A0_VECTOR))) Timer_A1(void)
{
    TA1CTL |= TACLR; // TACLR-> to clear TAR(Timer A1 Register), the clock divider logic (the divider setting remains unchanged), and the count direction
    TA1CTL &= ~TAIFG; // TAIFG-> Timer_A1 interrupt flag, 0b = No interrupt pending
    
    T_Counter +=1;
    if(T_Counter>=2)
    {
        __bic_SR_register_on_exit(LPM3_bits|GIE); //  Exit LPM3 and clear Globle interrupt
    }
    
}

///////////////////////////////////////////////////////////////////
//Interrupt service routine for ADC12
void __attribute__ ((interrupt(ADC12_VECTOR))) ADC12_ISR (void)
{
    __bic_SR_register_on_exit(LPM0_bits | GIE); // Exit LPM0 and clear Globle interrupt
    
}

//////////////////////////////////////////////




