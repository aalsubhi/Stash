
#include <ADC.h> // inculde ADC library
#include <SD.h>
#include <SPI.h>
#include <TimeLib.h>
#define TIME_HEADER  "T"   // Header tag for serial time sync message


#define HarvesterIN    A0
#define Main_Cap       A1
#define VCC            A2
#define TempSensor_Cap  A3
#define LeafWetnessSensor_Cap  A4
#define Radio_Cap       A5
#define Slush_Cap       A6
#define TempSensor_Gate  23
#define LeafWetnessSensor_Gate  22
#define Radio_Gate 21

#define LED  13
unsigned long EndTimetMillis;
const long RecordTime = 180000; //180000=3mins, 300000 = 5 mins, 10ms, 1800000= 30min, 60000 = 1 min // change to any valaue that you want in milisecond
unsigned long StartTimetMillis;
 int StartFlag = 1;

 ADC *adc = new ADC(); // adc object
const int chipSelect = BUILTIN_SDCARD;
 File dataFile ;


void setup()
{
//  pinMode(TempSensor_Gate,INPUT_PULLDOWN);
//  pinMode(LeafWetnessSensor_Gate,INPUT_PULLDOWN);
//  pinMode(Radio_Gate,INPUT_PULLDOWN);
  pinMode(LED,OUTPUT);
  setSyncProvider( getTeensy3Time); // send sync request to teensy 
  if (!SD.begin(chipSelect)) 
  {
   // Serial.println("Card failed, or not present");
    // don't do anything more:
    return;
  }

  else{
    
      digitalWrite(LED, HIGH);
      // open the file. note that only one file can be open at a time,
      dataFile = SD.open("DataLog.txt", FILE_WRITE);
  }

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
// if (Serial.available()) //check if teensy is connected
//   {
//      processSyncMessage(); // syncy teeny to PC time
//    }
//  
 delay(10);

 
}

void loop()
{
   
 if (StartFlag == 1)
    {
      StartTimetMillis = millis();
      StartFlag =0;
    }
 // make a string for assembling the data to log:
   
//  String timeStamp1 = String(hour());
//         timeStamp1 += ":";
//         timeStamp1 += String(minute());
//         timeStamp1 +=":";
//         timeStamp1 += String(second());
// String  timeStamp2 = String (day());
//         timeStamp2 += ":";
//         timeStamp2 += String(month());
//         timeStamp2 +=":";
//         timeStamp2 += String(year());
         
  String dataString1 ="";
     
//     dataString1 += String (adc->analogRead(HarvesterIN));
//     dataString1 +=",";
//     dataString1 += String (adc->analogRead(Main_Cap));
     dataString1 += String ((millis()-StartTimetMillis));
     dataString1 +=",";
     dataString1 += String (adc->analogRead(VCC));

// String dataString2 =",";
//     
//     dataString2 += String (adc->analogRead(TempSensor_Cap));
//     dataString2 +=",";
//     dataString2 += String (adc->analogRead(LeafWetnessSensor_Cap));
//     dataString2 +=",";
//     dataString2 += String (adc->analogRead(Radio_Cap));

// String dataString3 =",";
//     
//     dataString3 += String (adc->analogRead(Slush_Cap));
//     dataString3 +=",";
//     dataString3 += String (digitalRead(TempSensor_Gate));
//     dataString3 +=",";
//     dataString3 += String (digitalRead(LeafWetnessSensor_Gate));
//      dataString3 +=",";
//     dataString3 += String (digitalRead(Radio_Gate));
     
    
  
  // if the file is available 
  if (dataFile) {
    //dataFile.print(timeStamp1);
    //dataFile.print(timeStamp2);
    dataFile.print(dataString1);
    //dataFile.print(dataString2);
   // dataFile.print(dataString3);
    dataFile.println();
    EndTimetMillis =  millis();
     if (EndTimetMillis-StartTimetMillis >= RecordTime)
     {
          
        dataFile.close();
        digitalWrite(LED, LOW);
        exit(0);

     }

  }  
}


/*  code to process time sync messages from the serial port   */

void processSyncMessage() {
  unsigned long pctime;
  const unsigned long DEFAULT_TIME = 1357041600; // Jan 1 2013 

  if(Serial.find(TIME_HEADER)) {
     pctime = Serial.parseInt();
   
     if( pctime >= DEFAULT_TIME) 
     { // check the value is a valid time (greater than Jan 1 2013)
       setTime(pctime); 
     }
  }
  
}


time_t getTeensy3Time()
{
  return Teensy3Clock.get();
}
