import serial
import getopt, sys, os
inputfile1=' '
fullCmdArguments = sys.argv
import csv
import time
argumentList = fullCmdArguments[1:]
inputfile1 = argumentList[0]
with open(inputfile1) as _file1:
    csv_reader= csv.reader(_file1, delimiter=',')
    IV_Data = list(csv_reader)

serialPort = '/dev/cu.usbmodem1411'
ser = serial.Serial(serialPort,9600)
On= 'OUT1' #turn ON
Off= 'OUT0' #turn Off
I= 'ISET1:0.00' #set current value
V = 'VSET1:0.00'     #set voltage

ser.write(I.encode("ascii")) # send the I value to the power supply
ser.write(V.encode("ascii")) #send the V value to to the power supply

ser.write(On.encode("ascii")) #turn power supply on
time.sleep(10000)
"""
for i in range(len(IV_Data)):
        if i !=0 :
                I= 'ISET1:'+IV_Data[i][1] #set current value
                V = 'VSET1:'+IV_Data[i][0]     #set voltage
                #print(I)
                #print(V)
                #print(IV_Data[i][0]+","+IV_Data[i][1])
                ser.write(I.encode("ascii")) # send the I value to the power supply
                ser.write(V.encode("ascii")) #send the V value to to the power supply
                time.sleep(0.2)
"""
ser.write(Off.encode("ascii")) #turn power supply off
#Get_I = 'ISET1?' # request the current I setting
#ser.write(Get_I.encode("ascii")) # send the request to the power supply

#response = []
#c = ser.read(1).decode('ascii')

#while len(c) > 0 and ord(c) != 0:
	#response.append(c)
	#if len(response) == 6:
		#break
	#c = ser.read(1).decode('ascii')


#print(response)
