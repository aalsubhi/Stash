
/* This code is written to evaluate slush cap using real application where accelerametor is used to estimate human activity. The accelerametor fires interupt every~2.2s based on the selected FIFO size (26 samples) and tha=e selected sampling rate (12.5HZ).
 
 It runs on msp430fr5989 at 1MHz .
 written by Arwa Alsubhi, Feb, 2021.
 */


#include <msp430fr5989.h>
#include <stdint.h>
#include "../../../../radio_lib/cc1101.h"
#include <stdlib.h>

#define FIFO_CONTROL_REGISTER 0x28
#define FIFO_SAMPLES_REGISTER 0x29
#define FIFO_ENTRIES_REGISTER 0x0c
#define FIFO_MAX_LENGTH  0x200     //512
#define INTMAP1_REGISTER 0x2a
#define FILTER_CONTROL_REGISTER 0x2C
#define TIMERA0_THRESHOLD 10
#define TX_BUFFER_SIZE 18  // 61 is the maximum cc1101 radio PK size
#define FRAM_BUFFER_SIZE 16
#define SAMPLES  0x1A
#define DEVICE_ID 77  ///66 = Stash , 77 = ReconfigStorage , 99 = SmallUFOP,  88 = largeUFOP
// 0x1A= 26 , 0x10 = 16 , 0xC=12


//////functions declaration/////////////////
void Ports_config();
void TimerA_config();
void Clocks_config();
void ADC12_config();
void Radio_Pins_config();
void ACCEL_SPI_config();
void delayMillisec(unsigned long millis); /* delayMilliss */
void ACCEL_DATA_pinINT_config();
void ADXL362_Init(uint8_t FIFOsize);
void ACCEL_Pins_config();
void Cap1_config();
void Cap2_config();
void Cap3_config();
void Cap4_config();
void Cap1_DeConfig();
void Cap2_DeConfig();
void Cap3_DeConfig();
void Cap4_DeConfig();
///////////////////persistent variables declaration and initialization ///////////////////////////////////
uint8_t __attribute__((section(".persistent"))) FRAMBuffer1[FRAM_BUFFER_SIZE]={0}; // set the size of  FRAM buffer as the TX radio buffer

uint8_t __attribute__((section(".persistent"))) CusTARD[1011] ={255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 248, 244, 240, 236, 232, 228, 224, 221, 217, 214, 211, 207, 204, 201, 198, 195, 192, 189, 186, 183, 180, 178, 175, 172, 170, 167, 165, 163, 160, 158, 156, 154, 151, 149, 147, 145, 143, 141, 139, 137, 135, 134, 132, 130, 128, 127, 125, 123, 122, 120, 119, 117, 116, 114, 113, 111, 110, 108, 107, 106, 104, 103, 102, 101, 99, 98, 97, 96, 95, 94, 92, 91, 90, 89, 88, 87, 86, 85, 84, 83, 82, 81, 80, 79, 79, 78, 77, 76, 75, 74, 73, 73, 72, 71, 70, 70, 69, 68, 67, 67, 66, 65, 64, 64, 63, 62, 62, 61, 61, 60, 59, 59, 58, 58, 57, 56, 56, 55, 55, 54, 54, 53, 53, 52, 52, 51, 51, 50, 50, 49, 49, 48, 48, 47, 47, 46, 46, 46, 45, 45, 44, 44, 43, 43, 43, 42, 42, 41, 41, 41, 40, 40, 40, 39, 39, 39, 38, 38, 38, 37, 37, 37, 36, 36, 36, 35, 35, 35, 34, 34, 34, 34, 33, 33, 33, 32, 32, 32, 32, 31, 31, 31, 31, 30, 30, 30, 30, 29, 29, 29, 29, 28, 28, 28, 28, 28, 27, 27, 27, 27, 26, 26, 26, 26, 26, 25, 25, 25, 25, 25, 25, 24, 24, 24, 24, 24, 23, 23, 23, 23, 23, 23, 22, 22, 22, 22, 22, 22, 21, 21, 21, 21, 21, 21, 20, 20, 20, 20, 20, 20, 20, 19, 19, 19, 19, 19, 19, 19, 19, 18, 18, 18, 18, 18, 18, 18, 18, 17, 17, 17, 17, 17, 17, 17, 17, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

uint8_t __attribute__((section(".persistent"))) T_Counter =0;
uint16_t __attribute__((section(".persistent"))) GT_Counter =0;
////////////////////////////////////////////////////////////////////////////
volatile uint16_t On_Time_counter;

int main(void)
{
    ////////////////variables declaration and initialization ////////////////////
    
    uint16_t TimeADC=0, EstimatedTime_ins = 0;
    int16_t totalValues;
    uint8_t Config_storage_num;
    uint8_t FIFO_array[(SAMPLES*6)+1], EnergyEstimation = 0, j=0;
    uint16_t i=0;
    uint16_t FIFOsize= SAMPLES*6;
    uint8_t newReading =0;
    uint8_t TX_buffer[TX_BUFFER_SIZE] = {0};
    WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
    PM5CTL0 &= ~LOCKLPM5;
    Ports_config(); //  setting all unused ports as input with pull down resistors and the used ones as input only
    P3DIR |= BIT7;                 // set ACCEL_gate P3.7 as output
    P3OUT &=~ BIT7;                 // set P3.7 low
    
    Clocks_config(); // configure the clocks first in order to configure the TimerA0
    
    P3OUT |= BIT7;                 // set P3.7 high to turn on ACCEL
    
    ADC12_config(); // configure ADC12 module
    
    // Configure P1.3 for ADC to read data from Time_ADC
    P1SEL1 |= BIT3;
    P1SEL0 |= BIT3;
    
    ///////////////////////get Time ADC reading///////////////////////////
    
    ADC12CTL0 |= ADC12SC| ADC12ENC; // enable single ADC conversion
    //    P3OUT |= BIT7;                 // set P3.7 high for debugging
    while(ADC12CTL1 & ADC12BUSY){
        _bis_SR_register(LPM0_bits | GIE);     // LPM0, ADC12_ISR will force exit
    }
    //    P3OUT &=~ BIT7;                 // set P3.7 low for debugging
    TimeADC = ADC12MEM0;                      // Save MEM0 value
    ADC12CTL0 &= ~ADC12ENC;                  //disable ADC conversion
    P1DIR &=~ BIT3;                // set Time_ADC as input to conserve power
    
    ////check for the high edge case
    if (TimeADC>1010)
    {
        T_Counter += 0;
        EstimatedTime_ins =0;
    }
    ///Ues CusTARD look up table to get the time relates to the TimeKeeper ADC reading
    else
    {
        T_Counter += CusTARD[TimeADC];
        EstimatedTime_ins = CusTARD[TimeADC];
    }
    
    if (EstimatedTime_ins <= 70 )
    {
        Config_storage_num =1;
        while(Config_storage_num <5) //4 is a max number of caps
        {
            
            switch(Config_storage_num)
            {
                    
                case 1:
                    Cap1_config();
                    break;
                    
                case 2 :
                    Cap2_config();
                    break;
                    
                case 3 :
                    Cap3_config();
                    break;
                    
                case 4 :
                    Cap4_config();
                    break;
                    
            }
            Config_storage_num  +=1;
        }
        
        
    }
    
    else //deconfig all 4 CAPs, since outage was more than a minute
    {
        Config_storage_num = 4;
        while(Config_storage_num > 0)
        {
            
            switch(Config_storage_num)
            {
                    
                case 1:
                    Cap1_DeConfig();
                    break;
                    
                case 2 :
                    Cap2_DeConfig();
                    break;
                    
                case 3 :
                    Cap3_DeConfig();
                    break;
                    
                case 4 :
                    Cap4_DeConfig();
                    break;
                    
            }
            
            Config_storage_num  -=1;
        }
        
    }
    
    
    
    
    
    P5DIR |= BIT0;                 // set Radio Gate(P5.0) as output
    P2DIR &=~BIT7;                 // set Radio_INT P2.7 as input
    P2DIR |= BIT0;                  // set Time_Charge(P2.0) as output
    
    
    ACCEL_SPI_config();                   //configure SPI module and accelerometer pins for SPI interface
    ADXL362_Init(SAMPLES); //configure ADXL and the FIFO interrupt and size
    ACCEL_Pins_config();
    
    ACCEL_DATA_pinINT_config();           // configure accelerometer Data interrupt pin
    
    P2OUT |=BIT0;                   //start to charge the time keeper cap by driving Time charge pin high
    
    On_Time_counter = 0;
    
    for(;;)
    {
        
        
        
        __bis_SR_register(LPM4_bits | GIE); // Enter LPM4 w/ interrupts
        
        T_Counter +=2;                          //increment the time counter by 2s based on the selected sample # and sampleing rate of the accelerometer
        On_Time_counter += 2;
        ACCEL_SPI_config();                   //configure SPI module and accelerometer pins for SPI interface
        
        ///////////////////////Read ADXL FIFO using DMA//////////////////
        /*config DMA for RX and TX*/
        UCA1IFG &= ~( UCRXIFG + UCTXIFG);
        /* DMA trigger setup */
        DMACTL0 |= DMA0TSEL_16 ; //DMA0TSEL_16 -> UCA1RXIFG as trigger (this is from the datasheet)
        DMACTL0 |= DMA1TSEL_17 ; //DMA1TSEL_17 -> UCA1TXIFG as trigger (this is from the datasheet)
        /* Source DMA0 address: receive register.  */
        __data16_write_addr((unsigned short) &DMA0SA, (unsigned short) &UCA1RXBUF); //set the address of UCB0RXBUF register
        /* Destination DMA0 address: the user data buffer. */
        __data16_write_addr((unsigned short) &DMA0DA, (unsigned short) &FIFO_array);  // the address of the array to save the recived bytes
        /* The size of the block to be transferred */
        DMA0SZ = FIFOsize;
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
        DMA1SZ = FIFOsize-1;
        /* Configure the DMA transfer*/
        DMA1CTL =
        DMADT_0 |                         /* Single transfer mode */
        DMASBDB ;                        /* Byte mode */
        
        
        PJOUT &= ~ BIT2; // start transmission
        /* Kick off the transfer by sending the the FIFO reading command */
        UCA1TXBUF = 0x0D;
        /* Wait for previous tx to complete. */
        while (!(UCA1IFG & UCTXIFG));
        /* Setting TXBUF clears the TXIFG flag. */
        DMA1CTL = DMAEN;                            /* Enable DMA1 */
        UCA1TXBUF = 0x00; // Send a dummy value
        _bis_SR_register(LPM2_bits | GIE); // Enter LPM0 w/ interrupts // wait till done
        //////////////////////////////////////End FIFO Read////////////////////////////////
        
        ACCEL_Pins_config(); // reconfig accelerometer spi pins as input to conserve power
        
        //        P3OUT |= BIT7;  //set P3.7 high for debugging
        ///////////shifting/masking to get the actual acceleration data from the FIFO array (see ADXL362 datasheet for details), and calculate human activity
        j =1;
        totalValues = 0;
        
        while(j < (FIFOsize+1)-6)
        {
            //mask off data type 2 bits (bit14 and bit15)--see datasheet, combine low byte
            int16_t X_Reading = ((FIFO_array[j+1] & 0x3F) << 8) | FIFO_array[j];
            
            // get sign bits(bit12 and bit13) , copy into B15, B14, combine
            totalValues += ((X_Reading & 0x3000) << 2) | X_Reading;
            
            
            //mask off data type 2 bits (bit14 and bit15)--see datasheet, combine low byte
            int16_t Y_Reading = ((FIFO_array[j+3] & 0x3F) << 8) | FIFO_array[j+2];
            
            // get sign bits(bit12 and bit13) , copy into B15, B14, combine
            totalValues += ((Y_Reading & 0x3000) << 3) | Y_Reading;
            
            //mask off data type 2 bits (bit14 and bit15)--see datasheet, combine low byte
            int16_t Z_Reading = ((FIFO_array[j+5] & 0x3F) << 8) | FIFO_array[j+4];
            
            // get sign bits(bit12 and bit13) , copy into B15, B14, combine
            totalValues += ((Z_Reading & 0x3000) << 3) | Z_Reading;
            
            j +=6;
        }
        
        EnergyEstimation = abs(totalValues);
        
        newReading =1;
        
        //shift the all readings to make a space for a new reading at the front
        for (i=FRAM_BUFFER_SIZE; i>1; i--)
        {
            FRAMBuffer1[i]=FRAMBuffer1[i-2];
        }
        FRAMBuffer1[0] =T_Counter;   //  //increment the time by 2s based on the selected sample # and sampleing rate of the accelerometer
        FRAMBuffer1[1] = (uint8_t)(EnergyEstimation & 0xff);  // mask to get the low byte. I need to fit the value in one byte
        //        P3OUT &=~ BIT7;                 // set P3.7 low for debugging
        T_Counter =0;
        GT_Counter +=1;
        
        if ( (P2IN & BIT7) && newReading ) //  if the radio capacitor is charged..  and a new reading stored in FRAM
        {
            
            //loading some info to TXbuffer
            TX_buffer[0]= DEVICE_ID;
            TX_buffer[1]= 0;
            //            TX_buffer[1]= (uint8_t)(GT_Counter & 0xFF); //mask to get the low byte
            //            TX_buffer[2]= (uint8_t)(GT_Counter  >> 8 ); // shift to get the high byte
            //loading FRAM contents to TXbuffer
            for (i=0; i<FRAM_BUFFER_SIZE; i++)
            {
                TX_buffer[i+2] = FRAMBuffer1[i];
                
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
            
        }//end radio gate checking
        
        if (On_Time_counter >= 15 ) // increas the capcitance since the system is on for at least 15s without outages
        {
            Config_storage_num =1;
            while(Config_storage_num <5) //4 is a max number of caps
            {
                
                switch(Config_storage_num)
                {
                        
                    case 1:
                        Cap1_config();
                        break;
                        
                    case 2 :
                        Cap2_config();
                        break;
                        
                    case 3 :
                        Cap3_config();
                        break;
                        
                    case 4 :
                        Cap4_config();
                        break;
                        
                }
                Config_storage_num  +=1;
            }
            
        }
        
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
    P1REN = 0b00000101; // 3- enable pullup/down =1 , disable pullup/down = 0
    
    P2DIR = 0b00000000;
    P2OUT = 0b00000000;
    P2REN = 0b01001110;
    
    P3DIR = 0b00000000;
    P3OUT = 0b00000000;
    P3REN = 0b00001111;  
    
    P4DIR = 0b00000000;
    P4OUT = 0b00000000;
    P4REN = 0b11110001;
    
    P5DIR = 0b00000000;
    P5OUT = 0b00000000;
    P5REN = 0b11110110;
    
    P9DIR = 0b00000000;
    P9OUT = 0b00000000;
    P9REN = 0b11100011;
    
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
    UCA1BR0 = 0x01; //SMCLK = 1 MHZ divide by 1
    UCA1BR1 = 0;
    
    UCA1CTLW0 &= ~UCSWRST; // release UCA1 for operation
    
}
///////////////////////////////////////////
void ACCEL_Pins_config(){
    PJDIR  &= ~ BIT2; // set cs as input
    P3DIR  &= ~ BIT4; // set P3.4-> UCA1SIMO as input
    P3DIR  &= ~ BIT5; // set P3.5-> UCA1SOMI as input
    P3DIR  &= ~ BIT6;  // set P3.6-> UCA1CLK as input
    
}
/////////////////////////////////////////////
void Radio_Pins_config()
{
    // P1.4, P1.6, P1.7 , P5.3 as input
    P1DIR &= ~BIT6; //MOSI
    P1DIR &= ~ BIT7; //MISO
    P1DIR &= ~BIT4; // SCLK
    P5DIR &= ~BIT3 ;  // CS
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
    
    
    delayMillisec(1); //  0.5 ms delay is required after softreset
    
    
    PJOUT &= ~BIT2;   // start a new transmission
    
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
    
    
    PJOUT |= BIT2; // End transmission
    
    
    PJOUT &= ~BIT2; //start a new transmission
    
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
    
    PJOUT |= BIT2; // End transmission
    
    
    PJOUT &= ~BIT2; // start a new transmission
    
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
    
    PJOUT |= BIT2; // End transmission
    
    
    PJOUT &= ~BIT2; //start a new transmission
    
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
    
    
    
    PJOUT |= BIT2; // End transmission
    
    
    PJOUT &= ~BIT2;  // start a new transmission
    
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
    
    PJOUT |= BIT2; // End transmission
    
    PJOUT &= ~BIT2; // start a new transmission
    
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
    
    PJOUT |= BIT2; // End transmission
    
    
} // End of ADXL362_Init



////////////////////////////////////////
void Clocks_config()
{
    // configure clocks by using Clock System Control Registers (CSCTLx)
    CSCTL0 = CSKEY; // Unlock clock registers
    CSCTL1 = DCOFSEL_0;                       //DCOFSEL_6=  Set DCO to 8MHz , DCOFSEL_0 = Set DCO to 1MHz, DCOFSEL_3 = Set DCO to 4MHz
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
/////////////////////////////////////////////////////////////
void Cap1_config(){ //charge_ctrl pin P4.1, discharge_ctrl pin P2.4
    P4DIR |= BIT1; //set P4.1 as output
    P2DIR |= BIT4; //set P2.4 as output
    P2OUT &= ~BIT4; //drive P2.4 low to prevent discharging the persistant switch's cap
    P4OUT |= BIT1; // drive P4.1 high to close the switch
    
    
    
}
//////////////////////////////////////////////////////////

void Cap1_DeConfig(){
    P4DIR |= BIT1; //set P4.1 as output
    P2DIR |= BIT4; //set P2.4 as output
    P4OUT &= ~BIT1; // drive P4.1 low to open the switch (disconnecting Cap1)
    P2OUT |= BIT4; //drive P2.4 high to  discharge the persistant switch's cap
    __delay_cycles(100); //  100 = 100 us minimum delay  to discharge the persist cap
    P2OUT &= ~BIT4;
    
    
}
////////////////////////////////////////////////////////////
void Cap2_config(){
    //charge_ctrl pin P4.2, discharge_ctrl pin P2.5
    P4DIR |= BIT2; //set P4.2 as output
    P2DIR |= BIT5; //set P2.5 as output
    P4OUT |= BIT2; // drive P4.2 high to close the switch
    P2OUT &= ~BIT5; //drive P2.5 low to prevent discharging the persistant switch's cap
    
}
////////////////////////////////////////////////////////////
void Cap2_DeConfig(){
    P4DIR |= BIT2; //set P4.2 as output
    P2DIR |= BIT5; //set P2.5 as output
    P4OUT &= ~BIT2; // drive P4.2 low to open the switch (disconnecting Cap2)
    P2OUT |= BIT5; //drive P2.5 high to  discharge the persistant switch's cap
    __delay_cycles(100); //  100 = 100 us minimum delay to discharge the persist cap
    P2OUT &= ~BIT5;
    
}
////////////////////////////////////////////////////////////
void Cap3_config(){
    //charge_ctrl pin P4.3, discharge_ctrl pin P9.4
    P4DIR |= BIT3; //set P4.3 as output
    P9DIR |= BIT4; //set P9.4 as output
    P4OUT |= BIT3; // drive P4.3 high to close the switch
    P9OUT &= ~BIT4; //drive P9.4 low to prevent discharging the persistant switch's cap
}
////////////////////////////////////////////////////////////
void Cap3_DeConfig(){
    P4DIR |= BIT3; //set P4.3 as output
    P9DIR |= BIT4; //set P9.4 as output
    P4OUT &= ~BIT3; // drive P4.3 low to open the switch (disconnecting Cap3)
    P9OUT |= BIT4; //drive P9.4 high to  discharge the persistant switch's cap
    __delay_cycles(100); //  100 = 100 us minimum delay to discharge the persist cap
    P9OUT &= ~BIT4;
    
    
}
////////////////////////////////////////////////////////////
void Cap4_config(){
    //charge_ctrl pin P1.5, discharge_ctrl pin P9.3
    P1DIR |= BIT5; //set P1.5 as output
    P9DIR |= BIT3; //set P9.3 as output
    P1OUT |= BIT5; // drive P1.5 high to close the switch
    P9OUT &= ~BIT3; //drive P9.3 low to prevent discharging the persistant switch's cap
    
}
////////////////////////////////////////////////////////////
void Cap4_DeConfig(){
    P1DIR |= BIT5; //set P1.5 as output
    P9DIR |= BIT3; //set P9.3 as output
    P1OUT &= ~BIT5; // drive P1.5 low to open the switch (disconnecting Cap4)
    P9OUT |= BIT3; //drive P9.3 high to  discharge the persistant switch's cap
    __delay_cycles(100); //  100 = 100 us minimum delay to discharge the persist cap
    P9OUT &= ~BIT3;
    
    
    
}
////////////////////////////////////////////////////////////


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


