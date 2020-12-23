import time
import serial
import csv

PowerSupplyPort = '/dev/cu.usbmodem1421'


serial_power = serial.Serial(PowerSupplyPort,9600)
On= 'OUT1' #turn ON
Off= 'OUT0' #turn Off
I= 'ISET1:0.0001'    #set current value
V = 'VSET1:4.5'     #set voltage
serial_power.write(I.encode("ascii")) # send the I value to the power supply
time.sleep(0.1)
serial_power.write(V.encode("ascii")) #send the V value to to the power supply
time.sleep(0.1)
for i in range(4):
    serial_power.write(On.encode("ascii")) #turn power supply on
    time.sleep(7)
    serial_power.write(Off.encode("ascii")) #turn power supply off
    time.sleep(1)


#serial_power.write(Off.encode("ascii")) #turn power supply off
#time.sleep(2)
#serial_power.write(On.encode("ascii")) #turn power supply on
#time.sleep(40)

#serial_power.write(Off.encode("ascii")) #turn power supply off
#time.sleep(3)
#serial_power.write(On.encode("ascii")) #turn power supply on
#time.sleep(40)

#serial_power.write(Off.encode("ascii")) #turn power supply off
#time.sleep(4)
#serial_power.write(On.encode("ascii")) #turn power supply on
#time.sleep(40)

#serial_power.write(Off.encode("ascii")) #turn power supply off
#time.sleep(5)
#serial_power.write(On.encode("ascii")) #turn power supply on
#time.sleep(40)


#serial_power.write(Off.encode("ascii")) #turn power supply off
#time.sleep(6)
#serial_power.write(On.encode("ascii")) #turn power supply on
#time.sleep(40)
