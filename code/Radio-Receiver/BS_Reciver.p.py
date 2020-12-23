import serial
import os
from datetime import datetime
serialPort = '/dev/cu.usbmodem143103'
ser = serial.Serial(serialPort,9600)
print("Waiting for data... \n")
file_time = datetime.now().strftime("%Y-%m-%d_%I-%M-%S_%p")
#datafileName= "/Users/arwaalsubhi/Slush_Cap_Buffet/code/Radio-Receiver/Controlled_study_data/App5"+file_time+".txt"
datafileName= "/Users/arwaalsubhi/Slush_Cap_Buffet/experimentData/Results/BS_3minWalkingOutDoor_5PM_App5_t1.txt"
while True:
	line =ser.readline().decode("utf-8").rstrip('\n')
	print(line)
	f= open(datafileName,"a+")
	if line == '77':
		timeStamp = datetime.now().strftime("%Y-%m-%d_%I-%M-%S.%f_%p")+","
		f.write(timeStamp)
		f.write("SmallCap,")
	elif line == '88':
		timeStamp = datetime.now().strftime("%Y-%m-%d_%I-%M-%S.%f_%p")+","
		f.write(timeStamp)
		f.write("SlushCap,")
	elif line == '99':
		timeStamp = datetime.now().strftime("%Y-%m-%d_%I-%M-%S.%f_%p")+","
		f.write(timeStamp)
		f.write("LargeCap,")
	elif (line != "E"):#that's mean End of packet- E is sent through uart in the reciver C code
		f.write(line)
		f.write(",")
	elif (line == "E"):
		f.write("\n")

	f.close()
