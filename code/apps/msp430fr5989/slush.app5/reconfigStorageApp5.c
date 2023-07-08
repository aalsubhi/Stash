fCap1_config
/* This App is written to evaluate the reconfigurable storage aganist Slush cap in term of continuous sensing. The app will try to increase the front end capacitor gradually as long as the power outag is between 10s and 70s. When the outages last more than 70s, deactivate all the frontend cpacitors to use the small main cap on board. 
 This App for sensing tempreture every ~10 seconds using TimerA0 (fires every 0.5s) and CusTARD. Then write it to FRAM. When the radio is avilable, sends the whenever there is a new reading.
 
 This App runs on msp430fr5989 at 1MHz .
 This code is written by Arwa Alsubhi, Feb, 2023.
 */


#include <msp430fr5989.h>
#include <stdint.h>
#include "../../../radio_lib/cc1101.h"

#define TX_BUFFER_SIZE 18  // 61 is the maximum cc1101 radio PK size
#define FRAM_BUFFER_SIZE 14
//////functions declaration/////////////////
void Ports_config();
void TimerA_config();
void Clocks_config();
void Cap1_config();
void Cap2_config();
void Cap3_config();
void Cap4_config();
void Cap1_DeConfig();
void Cap2_DeConfig();
void Cap3_DeConfig();
void Cap4_DeConfig();
void Time_ADC_pins_config();
void TempSensor_ADC_pins_config();
void ADC12_config();
void Radio_Pins_config();
///////////////////persistent variables declaration and initialization ///////////////////////////////////

uint8_t __attribute__((section(".persistent"))) FRAMBuffer1[FRAM_BUFFER_SIZE]={0}; // set the size of  FRAM buffer as the TX radio buffer





uint8_t __attribute__((section(".persistent"))) CusTARD[1011] ={255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 248, 244, 240, 236, 232, 228, 224, 221, 217, 214, 211, 207, 204, 201, 198, 195, 192, 189, 186, 183, 180, 178, 175, 172, 170, 167, 165, 163, 160, 158, 156, 154, 151, 149, 147, 145, 143, 141, 139, 137, 135, 134, 132, 130, 128, 127, 125, 123, 122, 120, 119, 117, 116, 114, 113, 111, 110, 108, 107, 106, 104, 103, 102, 101, 99, 98, 97, 96, 95, 94, 92, 91, 90, 89, 88, 87, 86, 85, 84, 83, 82, 81, 80, 79, 79, 78, 77, 76, 75, 74, 73, 73, 72, 71, 70, 70, 69, 68, 67, 67, 66, 65, 64, 64, 63, 62, 62, 61, 61, 60, 59, 59, 58, 58, 57, 56, 56, 55, 55, 54, 54, 53, 53, 52, 52, 51, 51, 50, 50, 49, 49, 48, 48, 47, 47, 46, 46, 46, 45, 45, 44, 44, 43, 43, 43, 42, 42, 41, 41, 41, 40, 40, 40, 39, 39, 39, 38, 38, 38, 37, 37, 37, 36, 36, 36, 35, 35, 35, 34, 34, 34, 34, 33, 33, 33, 32, 32, 32, 32, 31, 31, 31, 31, 30, 30, 30, 30, 29, 29, 29, 29, 28, 28, 28, 28, 28, 27, 27, 27, 27, 26, 26, 26, 26, 26, 25, 25, 25, 25, 25, 25, 24, 24, 24, 24, 24, 23, 23, 23, 23, 23, 23, 22, 22, 22, 22, 22, 22, 21, 21, 21, 21, 21, 21, 20, 20, 20, 20, 20, 20, 20, 19, 19, 19, 19, 19, 19, 19, 19, 18, 18, 18, 18, 18, 18, 18, 18, 17, 17, 17, 17, 17, 17, 17, 17, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

volatile uint16_t __attribute__((persistent)) T_Counter =0;
uint8_t __attribute__((persistent)) NumSamples =0;
uint16_t __attribute__((persistent)) GT_Counter =0;
volatile uint16_t On_Time_counter;

////////////////////////////////////////////////////////////////////////////
int main(void)
{
    ////////////////variables declaration and initialization ////////////////////
    uint8_t i=0;
    uint8_t TX_buffer[TX_BUFFER_SIZE] = {0};
    uint16_t ADCvalue=0;
    uint16_t TimeADC=0,EstimatedTime_ins = 0;
    int32_t temp= 0;
    uint8_t DeviceID =77; //77 = ReconfigStorage
    uint8_t newReading =0;
    uint8_t Config_storage_num;
    
    WDTCTL = WDTPW + WDTHOLD; // Stop watchdog timer
    PM5CTL0 &= ~LOCKLPM5;
    Ports_config(); //  setting all unused ports as input with pull down resistors and the used ones as input only
    //    P3DIR |= BIT7;                 // set P3.7 as output for debugging
    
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
        EstimatedTime_ins =0; //outage is very short (less than 1 s)
    }
    ///Ues CusTARD look up table to get the time relates to the TimeKeeper ADC reading
    else
    {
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
    
    
    
    //add the estimated time off counter to the value in FRAM. each second counted by 2. TimerA fires each 0.5s
    T_Counter += (EstimatedTime_ins*2);
    P5DIR |= BIT0;                 // set Radio Gate(P5.0) as output
    PJDIR |= BIT1;                 // set tempreture Gate PJ.1 as output
    P2DIR &=~BIT7;                 // set Radio_INT P2.7 as input
    P3DIR &=~BIT3;                 // set TempSensor_INT P3.3 as input
    
    
    
    
    P2DIR |= BIT0; // set Time_Charge(P2.0) as output
    P2OUT |=BIT0; //start to charge the time keeper cap by driving Time charge pin high
    On_Time_counter = 0;
    TimerA_config(); // configure TimerA0
    
    
    for(;;)
    {
        
        __bis_SR_register(LPM3_bits | GIE); // Enter LPM3 w/ interrupts
        
        if (P3IN & BIT3) //check if the tempreture sensor is charged
        {
            //            P3OUT |=BIT7;  //drive P3.7 high for debugging
            TempSensor_ADC_pins_config();
            ADC12CTL0 &= ~ADC12ENC;                  //disable ADC conversion
            ADC12MCTL0 |= ADC12INCH_2 ;      // ADC12INCH_2-> A2 ADC input select; Vref = VCC = 2V
            //P4OUT |= BIT1;
            //turn on the tempreture sensor by driving the gate high
            PJOUT |=BIT1;
            __delay_cycles(5000); // wait 0.625 ms where typical temp turn on is 0.5 ms
            // Enable and start a single conversion
            ADC12CTL0 |= ADC12SC| ADC12ENC;
            while(ADC12CTL1 & ADC12BUSY);
            {
                _bis_SR_register(LPM0_bits | GIE); // LPM0, ADC12_ISR will force exit
            }
            ADCvalue = ADC12MEM0; // Save MEM0
            ADC12CTL0 &= ~ADC12ENC;                  //disable ADC conversion
            PJOUT &= ~BIT1; // turn off the tempreture sensor by driving the gate low
            P1DIR &= ~BIT2;                          // set up ADC pin P1.2 as input to save power
            
            //            P3OUT &= ~BIT7; // drive P3.7 low for debugging
            temp = (((ADCvalue *2000L)/4096L)-500L)/10L; // convert ADC reading to tempreture in C
            //shift the reading to get the new reading at the front
            for (i=FRAM_BUFFER_SIZE; i>1; i--)
            {
                FRAMBuffer1[i]=FRAMBuffer1[i-2];
            }
            FRAMBuffer1[0] = (uint8_t)(T_Counter/20);       // write the time for the current reading to FRAM
            FRAMBuffer1[1] = (uint8_t) temp ;               // write current reading to FRAM
            GT_Counter +=1;                                // increment the globle counter
            T_Counter=0;                                  //reset the time counter
            newReading =1;                                // set newreading flag
            if (NumSamples< FRAM_BUFFER_SIZE)
            {
                NumSamples +=1;                            //increment the number of Samples if it is less than the FRAM_BUFFER_SIZE
            }
            
        }//end tempreture sensor capacitor
        
        
        
        
        if ( (P2IN & BIT7) && newReading ) //  if the radio capacitor is charged..  and a new reading stored in FRAM
        {
            //loading some info to TXbuffer
            TX_buffer[0]= DeviceID;
            TX_buffer[1]= NumSamples;
            TX_buffer[2]= (uint8_t)(GT_Counter & 0xFF); //mask to get the low byte
            TX_buffer[3]= (uint8_t)(GT_Counter  >> 8 ); // shift to get the high byte
            //loading FRAM contents to TXbuffer
            for (i=0; i<FRAM_BUFFER_SIZE; i++)
            {
                TX_buffer[i+4] = FRAMBuffer1[i];
            }
            //turn on the radio by driving the gate high
            P5OUT |=BIT0;
            __delay_cycles(1);
            //Radio startup
            Init();
            SetDataRate(4); // Needs to be the same in Tx and Rx
            SetLogicalChannel(10); // Needs to be the same in Tx and Rx
            SetTxPower(4); // where 0 is the maximum and 7 is the minimum
            __delay_cycles(1);
            //            P3OUT |=BIT7;  //drive P3.7 high for debugging
            SendData(TX_buffer, TX_BUFFER_SIZE);
            //            P3OUT &= ~BIT7; // drive P3.7 low for debugging
            //turn off the radio by driving the gate low
            P5OUT &= ~BIT0;
            // configure all SPI pins of the Radio as input to save power
            Radio_Pins_config();
            newReading =0;
        }//end radio gate checking
        
        if (On_Time_counter >= 30 ) // increas the capcitance since the system is on for at least 15s without outages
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
    P1REN = 0b00000011; // 3- enable pullup/down =1 , disable pullup/down = 0
    
    P2DIR = 0b00000000;
    P2OUT = 0b00000000;
    P2REN = 0b01001110;
    
    P3DIR = 0b00000000;
    P3OUT = 0b00000000;
    P3REN = 0b11110111; //set pull down for P3.7 if not used for debugging
    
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
    PJREN = 0b11111101;
    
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

//////////////////////////////////////////
void TempSensor_ADC_pins_config()
{
    // Configure P1.2 for ADC to read data from tempreture sensor
    P1SEL1 |= BIT2;
    P1SEL0 |= BIT2;
}


//////////////////////////////////////
void Clocks_config()
{
    // configure clocks by using Clock System Control Registers (CSCTLx)
    CSCTL0 = CSKEY; // Unlock clock registers
    CSCTL1 = DCOFSEL_0;                       //DCOFSEL_6=  Set DCO to 8MHz , DCOFSEL_0 = Set DCO to 1MHz, DCOFSEL_3 = Set DCO to 4MHz
    CSCTL2 = SELA__VLOCLK | SELS__DCOCLK | SELM__DCOCLK; // SELA__VLOCLK = ACLK Source Select VLOCLK (10-kHz typical frequency),SMCLK = MCLK = DCO (1MHz)
    CSCTL3 = DIVA__8 | DIVS__1 | DIVM__1;     // DIVA_8 = ACLK Source Divider f(ACLK)/8 = 10kHz/8 = 1.25kHz/s = 1250 Hz/s, DIVS__1= set SMCLK divider to 1 ,  DIVM__1= set MCLK divider to1
    CSCTL4 &= ~VLOOFF; // 0b = VLO(Internal Very-Low-Power Low-Frequency Oscillator) is on // VLO=10-kHz
    CSCTL0_H = 0x00;  // Lock clock registers// Write access is disabled by writing an incorrect password in byte mode to the CSCTL0 upper byte (CSCTL0_H).
}
////////////////////////////////////////
void TimerA_config()
{
    
    // Configure TimerA0 and its interrupt
    TA0R = 0;        // reset the counter
    TA0CTL = TASSEL_1 + MC__UP + ID__2; //TA0CTL-> Timer A0 Control Registers, TASSEL_1-> Timer A clock source select 1 =ACLK, MC__UP-> Timer counts up to the value in  TAxCCR0 and count down to 0,
    //  ID__2 -> clock divider by 2, 1250 Hz/2= 625 Hz/s
    TA0CCR0 = 292; //  0.5s, TA0CCR0 (Timer A0 Capture Compare Register 0)-> 16-bit counter should not exced 65536 = 2^16 , since the clock is 625 Hz/s and the timer count mode is up 625 gives 1 seconds
    // note that VLOCLK is not Very accurate. you can test that by toggling a pin in the loop and use the scope to watch that pin to know the exact time for the timer
    TA0CCTL0 = CCIE;          //set TA0CCTL0->Timer_A0 Capture/Compare Control 0 Register to CCIE-> Capture/compare interrupt enable
    TA0CTL |=TAIE; // TAIE-> Timer_A interrupt enable. This bit enables the TAIFG interrupt request, 0b = Interrupt disabled, 1b = Interrupt enabled
    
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

//////////////////////////////////////////
void Cap1_config(){ //charge_ctrl pin P4.1, discharge_ctrl pin P2.4
    P4DIR |= BIT1; //set P4.1 as output
    P2DIR |= BIT4; //set P2.4 as output
    P2OUT &= ~BIT4; //drive P2.4 low to prevent discharging the persistant switch's cap
    P4OUT |= BIT1; // drive P4.1 high to close the switch
    
    
    
}
//////////////////////////////////////////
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
// for Interrupt service routine, don't use #pragma, it does not work with GNU compiler (gcc). it works only with TI compiler.
// use  "__attribute__" instead
/////////////////////////////////////////////////////////////////////
//Interrupt service routine for Timer_A0 to wake up from LPM3
void __attribute__ ((interrupt(TIMER0_A0_VECTOR))) Timer_A(void)
{
    TA0CTL |= TACLR; // TACLR-> to clear TAR(Timer A Register), the clock divider logic (the divider setting remains unchanged), and the count direction
    TA0CTL &= ~TAIFG; // TAIFG-> Timer_A interrupt flag, 0b = No interrupt pending
    
    T_Counter +=1;
    On_Time_counter +=1;
    if(T_Counter>=20)
    {
        __bic_SR_register_on_exit(LPM3_bits | GIE); //  Exit LPM3 and clear Globle interrupt
    }
    
}
///////////////////////////////////////////////////////////////////
//Interrupt service routine for ADC12
void __attribute__ ((interrupt(ADC12_VECTOR))) ADC12_ISR (void)
{
    __bic_SR_register_on_exit(LPM0_bits | GIE); // Exit LPM0 and clear Globle interrupt
    
}

//////////////////////////////////////////////
