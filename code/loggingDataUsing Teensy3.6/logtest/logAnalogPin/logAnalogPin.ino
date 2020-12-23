
#include <ADC.h> // inculde ADC library

#define Pin1            A2


unsigned char buf[2];
#define LED  13
unsigned long EndTimetMillis;
const long RecordTime = 660000; //4380000=73 mins, 1320000 =22mins , 3360000 = 56mins //3720000=62mins, 360000 = 6mins, 3180000 = 53 mins, 660000 = 11 mins, 3600000 =1 hour, 720000= 12mins,600000= 10 mins, 240000 = 4 mins, 180000=3mins, 300000 = 5 mins, 10ms, 1800000= 30min, 60000 = 1 min , 780000 = 13 mins// change to any valaue that you want in milisecond
uint32_t StartTimetMillis,StartTimetMicros;

byte response[8];
 int StartFlag = 0;
 ADC *adc = new ADC(); // adc object


void setup()
{
 Serial.begin(9600);
 pinMode(LED,OUTPUT);
  //Teensy has two ADC modules ADC0 and ADC1, So we need to congigure both modules since ADC pins use them.
  ////// ADC0 module/////
  adc->setAveraging(1, ADC_0); // set number of averages
  adc->setResolution(12, ADC_0); // set 12 bits of resolution for ADC0 module
  adc->setConversionSpeed(ADC_CONVERSION_SPEED::HIGH_SPEED,ADC_0); // change the conversion speed 
  adc->setSamplingSpeed(ADC_SAMPLING_SPEED::HIGH_SPEED,ADC_0); // change the sampling speed
  
  //////ADC1 module////////////////
  adc->setAveraging(1, ADC_1);
  adc->setResolution(12, ADC_1); // set 12 bits of resolution for ADC1 module
  adc->setConversionSpeed(ADC_CONVERSION_SPEED::HIGH_SPEED,ADC_1 ); // change the conversion speed 
  adc->setSamplingSpeed(ADC_SAMPLING_SPEED::HIGH_SPEED,ADC_1 ); // change the sampling speed

 
 delay(10);

  while(1)
  {

    if (Serial.available())
    {
        if(Serial.read()==1)
        {

            StartFlag =1;
            break;
          
        }
       
    }
    
  }
     
 digitalWrite(LED, HIGH);
    
}

void loop()
{
   if (StartFlag == 1)
    {
      StartTimetMillis = millis();
      //StartTimetMicros = micros();
      StartFlag =0;
    }
  

      timeStampMilliSecond = millis()-StartTimetMillis;
      uint16_t Pin1_ADC= adc->analogRead(Pin1);
          

            response[0] = (byte) Pin1_ADC & 0xff; 
            response[1] = (byte) (Pin1_ADC  >> 8) & 0xff;
            response[2] = timeStampMilliSecond & 0xFF; 
            response[3] = (timeStampMilliSecond >> 8) & 0xFF ;
            response[4] = (timeStampMilliSecond >> 16) & 0xFF ;
            response[5] = (timeStampMilliSecond >> 24) & 0xFF ;
            response[6] = 0xFF;
            response[7] = 0xFF;
          Serial.write(response, 8);   // send the reading through serial port to the pc

   
    EndTimetMillis =  millis();
   
     if (EndTimetMillis-StartTimetMillis >= RecordTime)
     {
          digitalWrite(LED, LOW);
        //exit(0);
          while(1)
  {

    if (Serial.available())
    {
        if(Serial.read()==1)
        {

            StartFlag =1;
            break;
          
        }
       
    }
    
  }
     
 digitalWrite(LED, HIGH);
     }

}
