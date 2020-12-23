slush.app1V1:(event detection)
every 2 second the light level will be sensed and if it's ,  the notification will be sent through radio.


slush.app1V3 (continuous sensing):
sense temperature every ~10 seconds using TimerA0 and sends the average of 3 readings at least when the radio is available, otherwise keep sampling and averaging 




slush.app2:(continuous sensing):
every 30 seconds the wetness of a plant , and the light level will be sensed and send through Radio.


slush.app3:(sense batch and send):
sense temperature every ~5 seconds and write the reading to FRAM and send the at least 15 readings when the radio is available.

Radio Receiver:
This folder has two versions of receiver software. one for each application, since each application sending different size of packet.

testCode:
has some codes to test different parts on different MCUs such as radio,and ADC reading. 
