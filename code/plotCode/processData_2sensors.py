import csv
import getopt, sys, os
#import matplotlib.pyplot as plt
inputfile1=' '
inputfile2=' '
outputfile3 =' '
# read commandline arguments, first
fullCmdArguments = sys.argv
# - further arguments
argumentList = fullCmdArguments[1:]
inputfile1 = argumentList[0]
path = os.path.dirname(argumentList[0])
inputfile2 =  path+'/'+argumentList[1]
inputfile3 = path+'/'+argumentList[2]
outputfile1 = path+'/'+"MCUs.csv"
outputfile2 =path+'/'+"lightSensors.csv"
outputfile3 =path+'/'+"wetnessSensors.csv"
outputfile4 = path+'/'+"Radios.csv"
MCUs=[]
lightSensors=[]
wetnessSensors=[]
Radios=[]


with open(inputfile1) as _file1:
    csv_reader= csv.reader(_file1, delimiter=',')
    Large_Cap_Data = list(csv_reader)
    #print (Large_Cap_Data)

_file1.close()

with open(inputfile2) as _file2:
    csv_reader= csv.reader(_file2, delimiter=',')
    Slush_Cap_Data = list(csv_reader)
    #print (Slush_Cap_Data)
_file2.close()



with open(inputfile3) as _file3:
    csv_reader= csv.reader(_file3, delimiter=',')
    Small_Cap_Data = list(csv_reader)
    #print (Small_Cap_Data)

_file3.close()
####################################################################
LargeCap_MCU_total_avaliable_time =0
SlushCap_MCU_total_avaliable_time =0
SmallCap_MCU_total_avaliable_time =0

LargeCap_lightSensor_total_avaliable_time =0
SlushCap_lightSensor_total_avaliable_time =0
SmallCap_lightSensor_total_avaliable_time =0

LargeCap_wetnessSensor_total_avaliable_time =0
SlushCap_wetnessSensor_total_avaliable_time =0
SmallCap_wetnessSensor_total_avaliable_time =0

LargeCap_Radio_total_avaliable_time =0
SlushCap_Radio_total_avaliable_time =0
SmallCap_Radio_total_avaliable_time =0

LargeCap_MCU_startTime = 0
LargeCap_MCU_endTime =0
LargeCap_MCU_startFlag = 0
LargeCap_lightSensor_startTime = 0
LargeCap_lightSensor_endTime = 0
LargeCap_lightSensor_startFlag = 0

LargeCap_wetnessSensor_startTime = 0
LargeCap_wetnessSensor_endTime = 0
LargeCap_wetnessSensor_startFlag = 0

LargeCap_Radio_startTime = 0
LargeCap_Radio_endTime = 0
LargeCap_Radio_startFlag = 0
LargeCap_Radio_startTime = 0
LargeCap_Radio_endTime = 0
LargeCap_Radio_startFlag = 0

SlushCap_MCU_startTime = 0
SlushCap_MCU_endTime =0
SlushCap_MCU_startFlag = 0
SlushCap_lightSensor_startTime = 0
SlushCap_lightSensor_endTime = 0
SlushCap_lightSensor_startFlag = 0

SlushCap_wetnessSensor_startTime = 0
SlushCap_wetnessSensor_endTime = 0
SlushCap_wetnessSensor_startFlag = 0

SlushCap_Radio_startTime = 0
SlushCap_Radio_endTime = 0
SlushCap_Radio_startFlag = 0
SlushCap_Radio_startTime = 0
SlushCap_Radio_endTime = 0
SlushCap_Radio_startFlag = 0

SmallCap_MCU_startTime = 0
SmallCap_Radio_startTime = 0
SmallCap_MCU_endTime =0
SmallCap_MCU_startFlag = 0
SmallCap_lightSensor_startTime = 0
SmallCap_lightSensor_endTime = 0
SmallCap_lightSensor_startFlag = 0

SmallCap_wetnessSensor_startTime = 0
SmallCap_wetnessSensor_endTime = 0
SmallCap_wetnessSensor_startFlag = 0

SmallCap_Radio_startTime = 0
SmallCap_Radio_endTime = 0
SmallCap_Radio_startFlag = 0

MCUs.append(['Part','startTime','endTime'])
lightSensors.append(['Part','startTime','endTime'])
wetnessSensors.append(['Part','startTime','endTime'])
Radios.append(['Part','startTime','endTime'])
for i in range(len(Large_Cap_Data)):
        #find start and end time for MCU to calculate total avaliablity time
        if int(Large_Cap_Data[i][3])== 1 and LargeCap_MCU_startFlag == 0:
                LargeCap_MCU_startTime = int(Large_Cap_Data[i][1])
                LargeCap_MCU_startFlag =1
        if int(Large_Cap_Data[i][3])== 0 and i !=0 and LargeCap_MCU_startFlag == 1 :
                LargeCap_MCU_endTime = int(Large_Cap_Data[i][1])
                LargeCap_MCU_startFlag=0
        if (LargeCap_MCU_endTime and LargeCap_MCU_startTime) and LargeCap_MCU_startFlag==0 and LargeCap_MCU_startTime != LargeCap_MCU_endTime:
                #print ("start time %f"%(LargeCap_MCU_startTime)+"end time %f"%(LargeCap_MCU_endTime))
                MCUs.append(['LargeCap',LargeCap_MCU_startTime*0.001, LargeCap_MCU_endTime*0.001])
                LargeCap_MCU_total_avaliable_time += LargeCap_MCU_endTime - LargeCap_MCU_startTime
                LargeCap_MCU_endTime =0
                LargeCap_MCU_startTime =0

        #find start and end time for lightSensor to calculate total avaliablity time
        if int(Large_Cap_Data[i][4])== 1 and LargeCap_lightSensor_startFlag == 0:
                LargeCap_lightSensor_startTime = int(Large_Cap_Data[i][1])
                LargeCap_lightSensor_startFlag =1
        if int(Large_Cap_Data[i][4])== 0 and i !=0 and LargeCap_lightSensor_startFlag == 1 :
                LargeCap_lightSensor_endTime = int(Large_Cap_Data[i][1])
                LargeCap_lightSensor_startFlag=0
        if (LargeCap_lightSensor_endTime and LargeCap_lightSensor_startTime) and LargeCap_lightSensor_startFlag==0 and LargeCap_lightSensor_startTime != LargeCap_lightSensor_endTime:
                
                lightSensors.append(['LargeCap',LargeCap_lightSensor_startTime*0.001, LargeCap_lightSensor_endTime*0.001])
                LargeCap_lightSensor_total_avaliable_time += LargeCap_lightSensor_endTime - LargeCap_lightSensor_startTime
                LargeCap_lightSensor_endTime =0
                LargeCap_lightSensor_startTime =0

          #find start and end time for wetnessSensor to calculate total avaliablity time
        if int(Large_Cap_Data[i][5])== 1 and LargeCap_wetnessSensor_startFlag == 0:
                LargeCap_wetnessSensor_startTime = int(Large_Cap_Data[i][1])
                LargeCap_wetnessSensor_startFlag =1
        if int(Large_Cap_Data[i][5])== 0 and i !=0 and LargeCap_wetnessSensor_startFlag == 1 :
                LargeCap_wetnessSensor_endTime = int(Large_Cap_Data[i][1])
                LargeCap_wetnessSensor_startFlag=0
        if (LargeCap_wetnessSensor_endTime and LargeCap_wetnessSensor_startTime) and LargeCap_wetnessSensor_startFlag==0 and LargeCap_wetnessSensor_startTime != LargeCap_wetnessSensor_endTime:
            
                wetnessSensors.append(['LargeCap',LargeCap_wetnessSensor_startTime*0.001, LargeCap_wetnessSensor_endTime*0.001])
                LargeCap_wetnessSensor_total_avaliable_time += LargeCap_wetnessSensor_endTime - LargeCap_wetnessSensor_startTime
                LargeCap_wetnessSensor_endTime =0
                LargeCap_wetnessSensor_startTime =0

        #find start and end time for Radio to calculate total avaliablity time
        if int(Large_Cap_Data[i][6])== 1 and LargeCap_Radio_startFlag == 0:
                LargeCap_Radio_startTime = int(Large_Cap_Data[i][1])
                LargeCap_Radio_startFlag =1
        if int(Large_Cap_Data[i][6])== 0 and i !=0 and LargeCap_Radio_startFlag == 1 :
                LargeCap_Radio_endTime = int(Large_Cap_Data[i][1])
                LargeCap_Radio_startFlag=0
        if (LargeCap_Radio_endTime and LargeCap_Radio_startTime) and LargeCap_Radio_startFlag==0 and LargeCap_Radio_startTime != LargeCap_Radio_endTime:
                #print ("start time %f"%(LargeCap_Radio_startTime)+"end time %f"%(LargeCap_Radio_endTime))
                Radios.append(['LargeCap',LargeCap_Radio_startTime*0.001, LargeCap_Radio_endTime*0.001])
                LargeCap_Radio_total_avaliable_time += LargeCap_Radio_endTime - LargeCap_Radio_startTime
                LargeCap_Radio_endTime =0
                LargeCap_Radio_startTime =0


LargeCap_MCU_total_avaliable_time *=  0.001
LargeCap_lightSensor_total_avaliable_time *=  0.001
LargeCap_wetnessSensor_total_avaliable_time *=  0.001
LargeCap_Radio_total_avaliable_time *=  0.001
print ("LargeCap MCU total avaliable time is %f"%(LargeCap_MCU_total_avaliable_time)+" Seconds")
print ("LargeCap lightSensor total avaliable time is %f"%(LargeCap_lightSensor_total_avaliable_time)+" Seconds")
print ("LargeCap wetnessSensor total avaliable time is %f"%(LargeCap_wetnessSensor_total_avaliable_time)+" Seconds")
print ("LargeCap Radio total avaliable time is %f"%(LargeCap_Radio_total_avaliable_time)+" Seconds")

if len(Large_Cap_Data) >1 :
        print ("LargeCap MCU starts at %s"%Large_Cap_Data[1][1]+" ms")
############################################################################################################

for i in range(len(Slush_Cap_Data)):
        #find start and end time for MCU to calculate total avaliablity time
        if int(Slush_Cap_Data[i][3])== 1 and SlushCap_MCU_startFlag == 0:
                SlushCap_MCU_startTime = int(Slush_Cap_Data[i][1])
                SlushCap_MCU_startFlag =1
        if int(Slush_Cap_Data[i][3])== 0 and i !=0 and SlushCap_MCU_startFlag == 1 :
                SlushCap_MCU_endTime = int(Slush_Cap_Data[i][1])
                SlushCap_MCU_startFlag=0
        if (SlushCap_MCU_endTime and SlushCap_MCU_startTime)and SlushCap_MCU_startFlag==0 and SlushCap_MCU_startTime != SlushCap_MCU_endTime:
                #print ("start time %f"%(SlushCap_MCU_startTime)+"end time %f"%(SlushCap_MCU_endTime))
                MCUs.append(['SlushCap',SlushCap_MCU_startTime*0.001, SlushCap_MCU_endTime*0.001])
                SlushCap_MCU_total_avaliable_time += SlushCap_MCU_endTime - SlushCap_MCU_startTime
                SlushCap_MCU_endTime =0
                SlushCap_MCU_startTime =0

        #find start and end time for lightSensor to calculate total avaliablity time
        if int(Slush_Cap_Data[i][4])== 1 and SlushCap_lightSensor_startFlag == 0:
                SlushCap_lightSensor_startTime = int(Slush_Cap_Data[i][1])
                SlushCap_lightSensor_startFlag =1
        if int(Slush_Cap_Data[i][4])== 0 and i !=0 and SlushCap_lightSensor_startFlag == 1 :
                SlushCap_lightSensor_endTime = int(Slush_Cap_Data[i][1])
                SlushCap_lightSensor_startFlag=0
        if (SlushCap_lightSensor_endTime and SlushCap_lightSensor_startTime)and SlushCap_lightSensor_startFlag==0 and SlushCap_lightSensor_startTime != SlushCap_lightSensor_endTime:
                #print ("start time %f"%(SlushCap_Sensor_startTime)+"end time %f"%(SlushCap_Sensor_endTime))
                lightSensors.append(['SlushCap',SlushCap_lightSensor_startTime*0.001, SlushCap_lightSensor_endTime*0.001])
                SlushCap_lightSensor_total_avaliable_time += SlushCap_lightSensor_endTime - SlushCap_lightSensor_startTime
                SlushCap_lightSensor_endTime = 0
                SlushCap_lightSensor_startTime = 0

        #find start and end time for wetnessSensor to calculate total avaliablity time
        if int(Slush_Cap_Data[i][5])== 1 and SlushCap_wetnessSensor_startFlag == 0:
                SlushCap_wetnessSensor_startTime = int(Slush_Cap_Data[i][1])
                SlushCap_wetnessSensor_startFlag =1
        if int(Slush_Cap_Data[i][5])== 0 and i !=0 and SlushCap_wetnessSensor_startFlag == 1 :
                SlushCap_wetnessSensor_endTime = int(Slush_Cap_Data[i][1])
                SlushCap_wetnessSensor_startFlag=0
        if (SlushCap_wetnessSensor_endTime and SlushCap_wetnessSensor_startTime)and SlushCap_wetnessSensor_startFlag==0 and SlushCap_wetnessSensor_startTime != SlushCap_wetnessSensor_endTime:
                #print ("start time %f"%(SlushCap_Sensor_startTime)+"end time %f"%(SlushCap_Sensor_endTime))
                wetnessSensors.append(['SlushCap',SlushCap_wetnessSensor_startTime*0.001, SlushCap_wetnessSensor_endTime*0.001])
                SlushCap_wetnessSensor_total_avaliable_time += SlushCap_wetnessSensor_endTime - SlushCap_wetnessSensor_startTime
                SlushCap_wetnessSensor_endTime = 0
                SlushCap_wetnessSensor_startTime = 0

        #find start and end time for radio to calculate total avaliablity time
        if int(Slush_Cap_Data[i][6])== 1 and SlushCap_Radio_startFlag == 0:
                SlushCap_Radio_startTime = int(Slush_Cap_Data[i][1])
                SlushCap_Radio_startFlag =1
        if int(Slush_Cap_Data[i][6])== 0 and i !=0 and SlushCap_Radio_startFlag == 1 :
                SlushCap_Radio_endTime = int(Slush_Cap_Data[i][1])
                SlushCap_Radio_startFlag=0
        if (SlushCap_Radio_endTime and SlushCap_Radio_startTime) and SlushCap_Radio_startFlag==0 and SlushCap_Radio_startTime != SlushCap_Radio_endTime:
                #print ("start time %f"%(SlushCap_Radio_startTime)+"end time %f"%(SlushCap_Radio_endTime))
                Radios.append(['SlushCap',SlushCap_Radio_startTime*0.001, SlushCap_Radio_endTime*0.001])
                SlushCap_Radio_total_avaliable_time += SlushCap_Radio_endTime - SlushCap_Radio_startTime
                SlushCap_Radio_endTime = 0
                SlushCap_Radio_startTime = 0

SlushCap_MCU_total_avaliable_time *=  0.001
SlushCap_lightSensor_total_avaliable_time *=  0.001
SlushCap_wetnessSensor_total_avaliable_time *=  0.001
SlushCap_Radio_total_avaliable_time *=  0.001
#print ("SlushCap MCU total avaliable time is %d"%SlushCap_MCU_total_avaliable_time+" micro Seconds")
print ("SlushCap MCU total avaliable time is %f"%(SlushCap_MCU_total_avaliable_time)+" Seconds")
print ("SlushCap lightSensor total avaliable time is %f"%(SlushCap_lightSensor_total_avaliable_time)+" Seconds")
print ("SlushCap wetnessSensor total avaliable time is %f"%(SlushCap_wetnessSensor_total_avaliable_time)+" Seconds")
print ("SlushCap Radio total avaliable time is %f"%(SlushCap_Radio_total_avaliable_time)+" Seconds")
print ("SlushCap MCU starts at %s"%Slush_Cap_Data[1][1]+" ms")

###########################################################################################
for i in range(len(Small_Cap_Data)):
        #find start and end time for MCU to calculate total avaliablity time
        if int(Small_Cap_Data[i][3])== 1 and SmallCap_MCU_startFlag == 0:
                SmallCap_MCU_startTime = int(Small_Cap_Data[i][1])
                SmallCap_MCU_startFlag =1
        if int(Small_Cap_Data[i][3])== 0 and i !=0 and SmallCap_MCU_startFlag == 1 :
                SmallCap_MCU_endTime = int(Small_Cap_Data[i][1])
                SmallCap_MCU_startFlag=0
        if (SmallCap_MCU_endTime and SmallCap_MCU_startTime)and SmallCap_MCU_startFlag==0 and SmallCap_MCU_startTime != SmallCap_MCU_endTime:
                #print ("start time %f"%(SmallCap_MCU_startTime)+"end time %f"%(SmallCap_MCU_endTime))
                MCUs.append(['SmallCap',SmallCap_MCU_startTime*0.001, SmallCap_MCU_endTime*0.001])
                SmallCap_MCU_total_avaliable_time += SmallCap_MCU_endTime - SmallCap_MCU_startTime
                SmallCap_MCU_endTime =0
                SmallCap_MCU_startTime =0

        #find start and end time for lightSensor to calculate total avaliablity time
        if int(Small_Cap_Data[i][4])== 1 and SmallCap_lightSensor_startFlag == 0:
                SmallCap_lightSensor_startTime = int(Small_Cap_Data[i][1])
                SmallCap_lightSensor_startFlag =1
        if int(Small_Cap_Data[i][4])== 0 and i !=0 and SmallCap_lightSensor_startFlag == 1 :
                SmallCap_lightSensor_endTime = int(Small_Cap_Data[i][1])
                SmallCap_lightSensor_startFlag=0
        if (SmallCap_lightSensor_endTime and SmallCap_lightSensor_startTime)and SmallCap_lightSensor_startFlag==0 and SmallCap_lightSensor_startTime != SmallCap_lightSensor_endTime:
                #print ("start time %f"%(SmallCap_Sensor_startTime)+"end time %f"%(SmallCap_Sensor_endTime))
                lightSensors.append(['SmallCap',SmallCap_lightSensor_startTime*0.001,SmallCap_lightSensor_endTime*0.001])
                SmallCap_lightSensor_total_avaliable_time += SmallCap_lightSensor_endTime - SmallCap_lightSensor_startTime
                SmallCap_lightSensor_endTime =0
                SmallCap_lightSensor_startTime =0
                
        #find start and end time for wetnessSensor to calculate total avaliablity time
        if int(Small_Cap_Data[i][5])== 1 and SmallCap_wetnessSensor_startFlag == 0:
                SmallCap_wetnessSensor_startTime = int(Small_Cap_Data[i][1])
                SmallCap_wetnessSensor_startFlag =1
        if int(Small_Cap_Data[i][5])== 0 and i !=0 and SmallCap_wetnessSensor_startFlag == 1 :
                SmallCap_wetnessSensor_endTime = int(Small_Cap_Data[i][1])
                SmallCap_wetnessSensor_startFlag=0
        if (SmallCap_wetnessSensor_endTime and SmallCap_wetnessSensor_startTime)and SmallCap_wetnessSensor_startFlag==0 and SmallCap_wetnessSensor_startTime != SmallCap_wetnessSensor_endTime:
                #print ("start time %f"%(SmallCap_Sensor_startTime)+"end time %f"%(SmallCap_Sensor_endTime))
                wetnessSensors.append(['SmallCap',SmallCap_wetnessSensor_startTime*0.001,SmallCap_wetnessSensor_endTime*0.001])
                SmallCap_wetnessSensor_total_avaliable_time += SmallCap_wetnessSensor_endTime - SmallCap_wetnessSensor_startTime
                SmallCap_wetnessSensor_endTime =0
                SmallCap_wetnessSensor_startTime =0

        #find start and end time for Radio to calculate total avaliablity time
        if int(Small_Cap_Data[i][6])== 1 and SmallCap_Radio_startFlag == 0:
                SmallCap_Radio_startTime = int(Small_Cap_Data[i][1])
                SmallCap_Radio_startFlag =1
                #print ("start time %f"%(SmallCap_Radio_startTime*0.001))
        if int(Small_Cap_Data[i][6])== 0 and i !=0 and SmallCap_Radio_startFlag == 1 :
                SmallCap_Radio_endTime = int(Small_Cap_Data[i][1])
                SmallCap_Radio_startFlag=0
                #print ("End time %f"%(SmallCap_Radio_endTime*0.001))
        if (SmallCap_Radio_endTime and SmallCap_Radio_startTime) and SmallCap_Radio_startFlag==0 and SmallCap_Radio_startTime != SmallCap_Radio_endTime:
                #print ("start time %f"%(SmallCap_Radio_startTime)+"end time %f"%(SmallCap_Radio_endTime))
                Radios.append(['SmallCap',(SmallCap_Radio_startTime*0.001),(SmallCap_Radio_endTime*0.001)])
                SmallCap_Radio_total_avaliable_time += SmallCap_Radio_endTime - SmallCap_Radio_startTime
                SmallCap_Radio_endTime =0
                SmallCap_Radio_startTime =0


SmallCap_MCU_total_avaliable_time *=  0.001
SmallCap_lightSensor_total_avaliable_time *=  0.001
SmallCap_wetnessSensor_total_avaliable_time *=  0.001
SmallCap_Radio_total_avaliable_time *=  0.001
print ("SmallCap MCU total avaliable time is %f"%(SmallCap_MCU_total_avaliable_time)+" Seconds")
print ("SmallCap lightSensor total avaliable time is %f"%(SmallCap_lightSensor_total_avaliable_time)+" Seconds")
print ("SmallCap wetnessSensor total avaliable time is %f"%(SmallCap_wetnessSensor_total_avaliable_time)+" Seconds")
print ("SmallCap Radio total avaliable time is %f"%(SmallCap_Radio_total_avaliable_time)+" Seconds")
if len(Small_Cap_Data) >1 :
        print ("SmallCap MCU starts at %s"%Small_Cap_Data[1][1]+" ms")

#################################################################################################



with open(outputfile1, 'w') as File1:
	writer = csv.writer(File1)
	writer.writerows(MCUs)

File1.close()


with open(outputfile2, 'w') as File2:
	writer = csv.writer(File2)
	writer.writerows(lightSensors)

File2.close()

with open(outputfile3, 'w') as File3:
	writer = csv.writer(File3)
	writer.writerows(wetnessSensors)

File3.close()

with open(outputfile4, 'w') as File4:
	writer = csv.writer(File4)
	writer.writerows(Radios)

File4.close()
