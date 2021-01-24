import serial
import os
from datetime import datetime
serialPort = '/dev/cu.usbmodem143103'
ser = serial.Serial(serialPort,9600)
print("Waiting for data... \n")
file_time = datetime.now().strftime("%Y-%m-%d_%I-%M-%S_%p")
datafileName= "/Users/arwaalsubhi/SlushCap/experimentData/Results/IndoorActivity/BS_20mins_walking_setting_indoor_vScalingdUp0.6_IScallingUp1.2.txt"
while True:
	line =ser.readline().decode("utf-8").rstrip(',')
	if(line):
                f= open(datafileName,"a+")
                timeStamp = datetime.now().strftime("%Y-%m-%d_%I-%M-%S.%f_%p")+","
                f.write(timeStamp)
                f.write(line)
                print(line)
                f.close()
