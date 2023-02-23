import serial
import os
from datetime import datetime
serialPort = '/dev/cu.usbmodem143103'
ser = serial.Serial(serialPort,9600)
print("Waiting for data... \n")
file_time = datetime.now().strftime("%Y-%m-%d_%I-%M-%S_%p")

#datafileName= "/Users/arwaalsubhi/SlushCap/experimentData/Results/sporadic_low_V3/t2/BS_15m_3mlow(0.4_1.1)_3moffApp5_t2.txt"
#datafileName= "/Users/arwaalsubhi/SlushCap/experimentData/Results/sporadic_high_V3/t3/BS_15m_10shigh_40sOff_App5_t3.txt"
#datafileName= "/Users/arwaalsubhi/SlushCap/experimentData/Results/hybird_low_high_V3/t3/BS_20m_12m_3mlow(0.4_1.1)_3moff_8m_10shigh_40sOff_App5_t3.txt"
datafileName= "/Users/arwaalsubhi/SlushCap/experimentData/Results/IndoorActivity_SolarTraces_V3/t3/BS_20mins_walking_setting_indoor3_vScalingdUp0.6_IScallingUp2.2_t3.txt"

#datafileName= "/Users/arwaalsubhi/SlushCap/experimentData/Results/tempExtra_test.txt"
#datafileName= "/Users/arwaalsubhi/SlushCap/experimentData/Results/IndoorActivity_thermalTraces/t3/BS_20mins_walking_setting_indoor_thermal_vScalingdUp0.1_IScallingUp1.7_then10_t3.txt"

while True:
	line =ser.readline().decode("utf-8").rstrip(',')
	if(line):
                f= open(datafileName,"a+")
                timeStamp = datetime.now().strftime("%Y-%m-%d_%I-%M-%S.%f_%p")+","
                f.write(timeStamp)
                f.write(line)
                print(line)
                f.close()
