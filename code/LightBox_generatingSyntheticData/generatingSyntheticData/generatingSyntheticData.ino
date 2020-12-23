int Light_pin = 10; //PWM 10 // value from 0 - 255
unsigned long EndTimetMillis;
const long RecordTime = 14000; //4200000= 70 mins, 3600000=60mins, 300000 = 5mins, 3000000 = 50 mins, 600000= 10 mins, 180000=3mins, 120000 = 2 mins, 240000 = 4mins 1200000 = 20 mins, 3600000 = 1 hour, 10ms, 1800000= 30min, 60000 = 1 min , 600000= 10 mins, 900000 = 15 mins// change to any valaue that you want in milisecond
unsigned long StartTimetMillis;
int StartFlag = 1;
long randNumber;
void setup() {
   Serial.begin(9600);
   pinMode(Light_pin, OUTPUT);
  

 randomSeed(analogRead(0));
 delay(1000);
}

void loop() {
  if (StartFlag == 1)
    {
      StartTimetMillis = millis();
      StartFlag =0;
    }

     
     analogWrite(Light_pin,36);
     delay(300000); //wait 5 mins
     //////////////////////////////
      analogWrite(Light_pin, 110);
      delay(300000); //wait 5 
     delay(17400); //wait 0.29 min
     analogWrite(Light_pin,34);
     delay(222600); //wait 3.71 mins
     analogWrite(Light_pin,36);
     delay(240000); //wait 4 min
     /////////////////////////////
     
//     analogWrite(Light_pin, 110);
//     delay(12000); //wait 0.1 min
//     analogWrite(Light_pin,34);
//     delay(54000); //wait 0.9 min
//     analogWrite(Light_pin,36);
//     delay(78000); //wait 1.3 mins
     ////////////////////////////
//     analogWrite(Light_pin, 110);
//     delay(90000); //wait 1.5 min
//     analogWrite(Light_pin,33);
//     delay(102000); //wait 1.7 mins
//     analogWrite(Light_pin,36);
//     delay(78000); //wait 1.3 mins
     /////////////////////////////
//     analogWrite(Light_pin, 110);
//     delay(90000); //wait 1.5 min
//     analogWrite(Light_pin,33);
//     delay(102000); //wait 1.7 mins
//     analogWrite(Light_pin,36);
//     delay(78000); //wait 1.3 mins
     ///////////////////////////////
//     analogWrite(Light_pin, 110);
//     delay(90000); //wait 1.5 min
//     analogWrite(Light_pin,33);
//     delay(102000); //wait 1.7 mins
//      analogWrite(Light_pin,36);
     delay(120000); //wait 2 mins
     analogWrite(Light_pin,0);
     exit(0);
    // randNumber = random(50, 255);
     //Serial.println(randNumber);
//    int i;
//    for (i=1; i<=3; i++)
//    {
//    analogWrite(Light_pin,75);
//    delay(190900); //wait 190.9 sec
//    analogWrite(Light_pin,255);
//    delay(100); //wait 0.1 sec
//    }
//
//    for (i=1; i<=120; i++)
//    {
//    analogWrite(Light_pin,75);
//    delay(4000); //wait 4 sec
//    analogWrite(Light_pin,255);
//    delay(1000); //wait 1 sec
//    }

    
//    for (i=1; i<=120; i++)
//    {
//     analogWrite(Light_pin,90);
//     delay(1000); //wait 1 sec
//     analogWrite(Light_pin, 70);
//     delay(4000); //wait 4 sec
//    }

//    for (i=1; i<=300; i++)
//    {
//     analogWrite(Light_pin,65);
//     delay(1000); //wait 1 sec
//     analogWrite(Light_pin, 110);
//     delay(1000); //wait 1 sec
//    }
//     analogWrite(Light_pin,105);
//     delay(600000); //wait 10 mins

//     
//     analogWrite(Light_pin, 75);
//     delay(299000); //wait 4.9 mins
//    analogWrite(Light_pin, 255);
//     delay(1000); //wait 1 sec
//        analogWrite(Light_pin, 75);
//     delay(299000); //wait 4.9 mins
//    analogWrite(Light_pin, 255);
//     delay(1000); //wait 1 sec
//     
//     analogWrite(Light_pin,80);
//     delay(299000); //wait 4.9 mins
//    analogWrite(Light_pin, 255);
//     delay(1000); //wait 1 sec
//      analogWrite(Light_pin, 80);
//     delay(299000); //wait 4.9 mins
//     analogWrite(Light_pin, 255);
//     delay(1000); //wait 1 sec
//     
//    analogWrite(Light_pin, 100);
//    delay(600000); //wait 10 mins
//    
//    analogWrite(Light_pin,35);
//     delay(4000); //wait 4 sec
//    analogWrite(Light_pin,60);
//     delay(2000); //wait 2 sec
//    delay(1200000); //wait 20 mins
 //analogWrite(Light_pin,38);
//    for (int i=1; i<=3; i++)   {
//    analogWrite(Light_pin,51);
//    delay(190900); //wait 190.9 sec
//    analogWrite(Light_pin,255);
//    delay(100); //wait 0.1 sec
//    }
//
//     for (int i=1; i<=3; i++)   {
//    analogWrite(Light_pin,51);
//    delay(190900); //wait 190.9 sec
//    analogWrite(Light_pin,255);
//    delay(1000); //wait 1 sec
//    }
//
//     for (int i=1; i<=3; i++)   {
//    analogWrite(Light_pin,51);
//    delay(190900); //wait 190.9 sec
//    analogWrite(Light_pin,255);
//    delay(1000); //wait 2 sec
//    }
//
//       for (int i=1; i<=3; i++)   {
//    analogWrite(Light_pin,51);
//    delay(190900); //wait 190.9 sec
//    analogWrite(Light_pin,255);
//    delay(3000); //wait 3 sec
//    }
//
//     for (int i=1; i<=3; i++)   {
//    analogWrite(Light_pin,51);
//    delay(190900); //wait 190.9 sec
//    analogWrite(Light_pin,255);
//    delay(4000); //wait 4 sec
//    }
//    
//     for (int i=1; i<=3; i++)   {
//    analogWrite(Light_pin,51);
//    delay(190900); //wait 190.9 sec
//    analogWrite(Light_pin,255);
//    delay(5000); //wait 5 sec
//    }
  //  EndTimetMillis = millis();
    
// if (EndTimetMillis-StartTimetMillis >= RecordTime)
//     {
//       analogWrite(Light_pin, 0); // turn off the light
//       exit(0); // stop the program
//     }
        
}
