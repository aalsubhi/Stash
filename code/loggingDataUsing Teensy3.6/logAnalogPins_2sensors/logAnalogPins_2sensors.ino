
#include <ADC.h> // inculde ADC library

#define VCC            A2
#define LeafWetnessSensor_INT  A4
#define Radio_INT       A1    
#define lightSensor_INT  A9
#define LeafWetnessSensor_Gate  A3
#define Radio_Gate A6
#define lightSensor_Gate A8
unsigned char buf[2];
#define LED  13
unsigned long EndTimetMillis;
const long RecordTime =3360000; //3360000 = 56mins, 3720000=62mins, 360000 = 6mins, 3180000 = 53 mins, 660000 = 11 mins, 3600000 =1 hour, 720000= 12mins,600000= 10 mins, 240000 = 4 mins, 180000=3mins, 300000 = 5 mins, 10ms, 1800000= 30min, 60000 = 1 min , 780000 = 13 mins// change to any valaue that you want in milisecond
uint32_t StartTimetMillis,StartTimetMicros;
byte currentData , currentState, previousState =-1;
unsigned long  timeStampMilliSecond;
byte response[6], CurrentData, PreviousData= -1;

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
      uint16_t VCC_ADC= adc->analogRead(VCC);
      uint16_t lightSensor_INT_ADC= adc->analogRead(lightSensor_INT);
      uint16_t Radio_INT_ADC= adc->analogRead(Radio_INT);
      uint16_t Radio_Gate_ADC= adc->analogRead(Radio_Gate);
      uint16_t lightSensor_Gate_ADC= adc->analogRead(lightSensor_Gate);
      uint16_t LeafWetnessSensor_INT_ADC =  adc->analogRead(LeafWetnessSensor_INT);
      uint16_t LeafWetnessSensor_Gate_ADC =  adc->analogRead(LeafWetnessSensor_Gate);

        if (VCC_ADC > 2100)
        {
          
          bitSet(CurrentData,0); //set bit0 =1
          
          }

          else{

             bitClear(CurrentData,0); //set bit0 =0
          }
        ///////////////////////////////////////////////
          if (lightSensor_INT_ADC > 2200)
        {
          
          bitSet(CurrentData,1); //set bit1 =1
          
          }

          else{

             bitClear(CurrentData,1); //set bit1 =0
          }


         /////////////////////////////////////////
          if (LeafWetnessSensor_INT_ADC > 2200)
        {
          
          bitSet(CurrentData,2); //set bit2 =1
          
          }

          else{

             bitClear(CurrentData,2); //set bit2 =0
          }
        ////////////////////////////////////////////
          if (Radio_INT_ADC > 2200)
        {
          
          bitSet(CurrentData,3); //set bit3 =1
          
          }

          else{

             bitClear(CurrentData,3); //set bit3 =0
          }

        ///////////////////////////////////////////
         if (lightSensor_Gate_ADC > 2200)
        {
          
          bitSet(CurrentData,4); //set bit4 =1
          
          }

          else{

             bitClear(CurrentData,4); //set bit4 =0
          }
         ///////////////////////////////////////////
           if (LeafWetnessSensor_Gate_ADC > 2200)
        {
          
          bitSet(CurrentData,5); //set bit5 =1
          
          }

          else{

             bitClear(CurrentData,5); //set bit5 =0
          }


        ///////////////////////////////////////////
         if (Radio_Gate_ADC > 2200)
        {
          
          bitSet(CurrentData,6); //set bit6 =1
          
          }

          else{

             bitClear(CurrentData,6); //set bit6 =0
          }


        ////////////////////////////////////////////
            if (CurrentData != PreviousData)
            {

//                Serial.print(CurrentData);
//       Serial.print(",");
//      Serial.print(VCC_ADC);
//      Serial.println();
 
//              Serial.print(timeStampMilliSecond);
//             Serial.print(",");
//               Serial.print(timeStampMicroSecond);
//             Serial.print(",");
//             Serial.print(VCC_ADC);
//             Serial.print("\n");
            response[0] = CurrentData; 
            response[1] = timeStampMilliSecond & 0xFF; 
            response[2] = (timeStampMilliSecond >> 8) & 0xFF ;
            response[3] = (timeStampMilliSecond >> 16) & 0xFF ;
            response[4] = (timeStampMilliSecond >> 24) & 0xFF ;
            response[5] = 0xFF;
             PreviousData = CurrentData;
          Serial.write(response, 6);   // send the reading through serial port to the pc
            }
           //delayMicroseconds(10);
//             Serial.print(timeStampMilliSecond);
//             Serial.print(",");
//             Serial.print(timeStampMicroSecond);
//             Serial.print(",");
//             Serial.print(VCC_ADC);
//             Serial.print("\n");


   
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
     previousState =-1; 
     PreviousData= -1;  

     }

}
