Radio Receiver:
This folder has two versions of receiver software. one for each application since each application sends a different packet structure.

radio_lib:
contains all radio library files

test code:
has some codes to test different parts on different MCUs such as radio,and ADC reading. 


PlotCode:
has multiple codes to clean up the collected data, process it and plot it.

PowerSuply:
python code to control the power supply through the computer usb.


customEmulation:
Emulation code edited to emulate some patterns to evaluate Stash.


LightBox_generatingSyntheticData:
Arduino firmware to control the light box for generating synthetic patterns to be recorded by Ekho

loggingDataUsing Teensy3.6:
to log the availability of Stash using Teensy, but it consumes a lot of power and kill Stash when energy is very low because it uses ADC

SDcard_logAnalogPins:
Teensy firmware to log ADC pin reading into SD card.

