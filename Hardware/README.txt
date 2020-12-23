hardwareCtrl: Currently I'm using the hardware control version of the slush cap.

peripheral_platform: has the design of all peripherals that used in slush cap experiment such as radio, one analog sensor, and two analog sensors.


MCU: has Flicker board design with the extra standard headers.




some issues:
MCU crashes after radio sending. To debug this issue, monitor the radio cap. if the voltage of radio cap drops below 1.8v, that what is causing the crashes. to solve this problem increases the interrupt threshold of the radio. 