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
path = os.path.dirname(argumentList[0]) #LargeCap
inputfile2 =  path+'/'+argumentList[1]  #Stash
inputfile3 = path+'/'+argumentList[2]   #Small
inputfile4 = path+'/'+argumentList[3]   #Reconfig
outputfile1 =path+'/'+"MCUs.csv"
outputfile2 =path+'/'+"Sensors.csv"
outputfile3 =path+'/'+"Radios.csv"
outputfile4 =path+'/'+"LargeCap.csv"
outputfile5 =path+'/'+"SlushCap.csv"
outputfile6 =path+'/'+"SmallCap.csv"
outputfile7 =path+'/'+"ReconfigCap.csv"

MCUs=[]
Sensors=[]
Radios=[]

LargeCap =[]
SlushCap=[]
SmallCap=[]
ReconfigCap=[]

with open(inputfile1) as _file1:
    csv_reader= csv.reader(_file1, delimiter=',')
    Large_Cap_Data = list(csv_reader)

_file1.close()

with open(inputfile2) as _file2:
    csv_reader= csv.reader(_file2, delimiter=',')
    Slush_Cap_Data = list(csv_reader)

_file2.close()



with open(inputfile3) as _file3:
    csv_reader= csv.reader(_file3, delimiter=',')
    Small_Cap_Data = list(csv_reader)

_file3.close()


with open(inputfile4) as _file4:
    csv_reader= csv.reader(_file4, delimiter=',')
    Reconfig_Cap_Data = list(csv_reader)

_file4.close()
####################################################################
LargeCap_MCU_total_avaliable_time =0
SlushCap_MCU_total_avaliable_time =0
SmallCap_MCU_total_avaliable_time =0
Reconfig_Cap_MCU_total_avaliable_time =0

LargeCap_Sensor_total_avaliable_time =0
SlushCap_Sensor_total_avaliable_time =0
SmallCap_Sensor_total_avaliable_time =0
Reconfig_Cap_Sensor_total_avaliable_time =0

LargeCap_Radio_total_avaliable_time =0
SlushCap_Radio_total_avaliable_time =0
SmallCap_Radio_total_avaliable_time =0
Reconfig_Cap_Radio_total_avaliable_time =0



LargeCap_MCU_startTime = 0
LargeCap_MCU_endTime =0
LargeCap_MCU_startFlag = 0
LargeCap_Sensor_startTime = 0
LargeCap_Sensor_endTime = 0
LargeCap_Sensor_startFlag = 0
LargeCap_Radio_startTime = 0
LargeCap_Radio_endTime = 0
LargeCap_Radio_startFlag = 0
LargeCap_Radio_startTime = 0
LargeCap_Radio_endTime = 0
LargeCap_Radio_startFlag = 0
LargeCap_SamplesNB = 0
LargeCap_PKNB = 0

SlushCap_MCU_startTime = 0
SlushCap_MCU_endTime =0
SlushCap_MCU_startFlag = 0
SlushCap_Sensor_startTime = 0
SlushCap_Sensor_endTime = 0
SlushCap_Sensor_startFlag = 0
SlushCap_Radio_startTime = 0
SlushCap_Radio_endTime = 0
SlushCap_Radio_startFlag = 0
SlushCap_Radio_startTime = 0
SlushCap_Radio_endTime = 0
SlushCap_Radio_startFlag = 0
SlushCap_SamplesNB = 0
SlushCap_PKNB = 0

SmallCap_MCU_startTime = 0
SmallCap_Radio_startTime = 0
SmallCap_MCU_endTime =0
SmallCap_MCU_startFlag = 0
SmallCap_Sensor_startTime = 0
SmallCap_Sensor_endTime = 0
SmallCap_Sensor_startFlag = 0
SmallCap_Radio_startTime = 0
SmallCap_Radio_endTime = 0
SmallCap_Radio_startFlag = 0
SmallCap_SamplesNB = 0
SmallCap_PKNB = 0

Reconfig_Cap_MCU_startTime = 0
Reconfig_Cap_Radio_startTime = 0
Reconfig_Cap_MCU_endTime =0
Reconfig_Cap_MCU_startFlag = 0
Reconfig_Cap_Sensor_startTime = 0
Reconfig_Cap_Sensor_endTime = 0
Reconfig_Cap_Sensor_startFlag = 0
Reconfig_Cap_Radio_startTime = 0
Reconfig_Cap_Radio_endTime = 0
Reconfig_Cap_Radio_startFlag = 0
Reconfig_Cap_SamplesNB = 0
Reconfig_Cap_PKNB = 0

MCUs.append(['Part','startTime','endTime'])
Sensors.append(['Part','startTime','endTime'])
Radios.append(['Part','startTime','endTime'])
LargeCap.append(['Part','startTime','endTime'])
SlushCap.append(['Part','startTime','endTime'])
SmallCap.append(['Part','startTime','endTime'])
ReconfigCap.append(['Part','startTime','endTime'])
for i in range(len(Large_Cap_Data)):
        #find how many PK is sent
        if int(Large_Cap_Data[i][6])== 1 and int(Large_Cap_Data[i+2][6])== 0 and  int(Large_Cap_Data[i][4])== 1:
                if float(Large_Cap_Data[i+2][1]) - float(Large_Cap_Data[i][1]) >0:
                        LargeCap_PKNB += 1
        #find how many sensor readings
        if int(Large_Cap_Data[i][5]) == 1 and int(Large_Cap_Data[i][3])== 1:
                LargeCap_SamplesNB += 1
        #find start and end time for MCU to calculate total avaliablity time
        if int(Large_Cap_Data[i][2])== 1 and LargeCap_MCU_startFlag == 0:
                LargeCap_MCU_startTime = float(Large_Cap_Data[i][1])
                LargeCap_MCU_startFlag =1
        if int(Large_Cap_Data[i][2])== 0 and i !=0 and LargeCap_MCU_startFlag == 1 :
                LargeCap_MCU_endTime = float(Large_Cap_Data[i][1])
                LargeCap_MCU_startFlag=0
        if (LargeCap_MCU_endTime and LargeCap_MCU_startTime):
            #print ("start time %f"%(LargeCap_MCU_startTime)+"end time %f"%(LargeCap_MCU_endTime))
            if (int (LargeCap_MCU_startTime*0.001) == int(LargeCap_MCU_endTime*0.001)):
                MCUs.append(['LargeCap',LargeCap_MCU_startTime*0.001, (LargeCap_MCU_endTime*0.001)+1])
                LargeCap.append(['MCU', LargeCap_MCU_startTime*0.001, LargeCap_MCU_endTime*0.001])

            else:
                MCUs.append(['LargeCap',LargeCap_MCU_startTime*0.001, LargeCap_MCU_endTime*0.001])
                LargeCap.append(['MCU', LargeCap_MCU_startTime*0.001, LargeCap_MCU_endTime*0.001])
            
            LargeCap_MCU_total_avaliable_time += LargeCap_MCU_endTime - LargeCap_MCU_startTime
#            if ((LargeCap_MCU_startTime*0.001 < 435)):
#                if ((LargeCap_MCU_endTime*0.001) < 435):
#                    MCUs_start.append(['LargeCap',LargeCap_MCU_startTime*0.001, LargeCap_MCU_endTime*0.001])
#                else:
#                    MCUs_start.append(['LargeCap',LargeCap_MCU_startTime*0.001, 435])
#            if ((LargeCap_MCU_endTime*0.001 >= 1305)):
#                if ((LargeCap_MCU_startTime*0.001) >= 1305):
#                    MCUs_end.append(['LargeCap',LargeCap_MCU_startTime*0.001, LargeCap_MCU_endTime*0.001])
#                else:
#                    MCUs_end.append(['LargeCap',1305, LargeCap_MCU_endTime*0.001])
            ########MCU_mid1#########
#            if ((LargeCap_MCU_startTime*0.001 <= 445)):
#                if ((LargeCap_MCU_endTime*0.001) >= 445):
#                    if((LargeCap_MCU_endTime*0.001) <= 870):
#                        MCUs_mid1.append(['LargeCap',70, LargeCap_MCU_endTime*0.001])
#                    else:
#                        MCUs_mid1.append(['LargeCap',70,307])
#            if ((LargeCap_MCU_startTime*0.001 > 70) and (LargeCap_MCU_startTime*0.001 < 307)  ):
#                if ((LargeCap_MCU_endTime*0.001) <= 307):
#                    MCUs_mid1.append(['LargeCap',LargeCap_MCU_startTime*0.001,LargeCap_MCU_endTime*0.001])
#                else:
#                    MCUs_mid1.append(['LargeCap',LargeCap_MCU_startTime*0.001,307])
            ################MCU_mid2###############
#            if ((LargeCap_MCU_startTime*0.001 <= 311)):
#                if ((LargeCap_MCU_endTime*0.001) >= 311):
#                    if((LargeCap_MCU_endTime*0.001) <= 550):
#                        MCUs_mid2.append(['LargeCap',311, LargeCap_MCU_endTime*0.001])
#                    else:
#                        MCUs_mid2.append(['LargeCap',311,550])
#            if ((LargeCap_MCU_startTime*0.001 > 311) and (LargeCap_MCU_startTime*0.001 < 550)  ):
#                if ((LargeCap_MCU_endTime*0.001) <= 550):
#                    MCUs_mid2.append(['LargeCap',LargeCap_MCU_startTime*0.001,LargeCap_MCU_endTime*0.001])
#                else:
#                    MCUs_mid2.append(['LargeCap',LargeCap_MCU_startTime*0.001,550])

            LargeCap_MCU_endTime =0
            LargeCap_MCU_startTime =0

        #find start and end time for Sensor to calculate total avaliablity time
        if int(Large_Cap_Data[i][3])== 1 and LargeCap_Sensor_startFlag == 0:
                LargeCap_Sensor_startTime = float(Large_Cap_Data[i][1])
                LargeCap_Sensor_startFlag =1
        if int(Large_Cap_Data[i][3])== 0 and i !=0 and LargeCap_Sensor_startFlag == 1 :
                LargeCap_Sensor_endTime = float(Large_Cap_Data[i][1])
                LargeCap_Sensor_startFlag=0
        if (LargeCap_Sensor_endTime and LargeCap_Sensor_startTime):
            #print ("start time %f"%(LargeCap_Sensor_startTime)+"end time %f"%(LargeCap_Sensor_endTime))
            if(int(LargeCap_Sensor_startTime*0.001) == int(LargeCap_Sensor_endTime*0.001)):
                Sensors.append(['LargeCap',LargeCap_Sensor_startTime*0.001, (LargeCap_Sensor_endTime*0.001)+1])
                LargeCap.append(['Sensor', LargeCap_Sensor_startTime*0.001, (LargeCap_Sensor_endTime*0.001)+1])
            else:
                Sensors.append(['LargeCap',LargeCap_Sensor_startTime*0.001, LargeCap_Sensor_endTime*0.001])
                LargeCap.append(['Sensor', LargeCap_Sensor_startTime*0.001, LargeCap_Sensor_endTime*0.001])
#            if ((LargeCap_Sensor_startTime*0.001 < 50)):
#                if ((LargeCap_Sensor_endTime*0.001) < 50):
#                    Sensors_start.append(['LargeCap',LargeCap_Sensor_startTime*0.001, LargeCap_Sensor_endTime*0.001])
#                else:
#                    Sensors_start.append(['LargeCap',LargeCap_Sensor_startTime*0.001, 50])
#            if ((LargeCap_Sensor_endTime*0.001 >= 570)):
#                if ((LargeCap_Sensor_startTime*0.001) >= 570):
#                    Sensors_end.append(['LargeCap',LargeCap_Sensor_startTime*0.001, LargeCap_Sensor_endTime*0.001])
#                else:
#                    Sensors_end.append(['LargeCap',570, LargeCap_Sensor_endTime*0.001])
            #########Sensors_mid1#######
#            if ((LargeCap_Sensor_startTime*0.001 <= 70)):
#                if ((LargeCap_Sensor_endTime*0.001) > 70):
#                    if ((LargeCap_Sensor_endTime*0.001) <= 307):
#                        Sensors_mid1.append(['LargeCap',70, LargeCap_Sensor_endTime*0.001])
#                    else:
#                        Sensors_mid1.append(['LargeCap',70, 307])
#            if ((LargeCap_Sensor_startTime*0.001 >= 70) and (LargeCap_Sensor_startTime*0.001 < 307) ):
#                if ((LargeCap_Sensor_endTime*0.001) <= 307):
#                    Sensors_mid1.append(['LargeCap',LargeCap_Sensor_startTime*0.001, LargeCap_Sensor_endTime*0.001])
#                else:
#                    Sensors_mid1.append(['LargeCap',LargeCap_Sensor_startTime*0.001,307])

            ####################Sensors_mid2#############
#            if ((LargeCap_Sensor_startTime*0.001 <= 311)):
#                if ((LargeCap_Sensor_endTime*0.001) > 311):
#                    if ((LargeCap_Sensor_endTime*0.001) <= 550):
#                        Sensors_mid2.append(['LargeCap',311, LargeCap_Sensor_endTime*0.001])
#                    else:
#                        Sensors_mid2.append(['LargeCap',311, 550])
#            if ((LargeCap_Sensor_startTime*0.001 >= 311) and (LargeCap_Sensor_startTime*0.001 < 550) ):
#                if ((LargeCap_Sensor_endTime*0.001) <= 550):
#                    Sensors_mid2.append(['LargeCap',LargeCap_Sensor_startTime*0.001, LargeCap_Sensor_endTime*0.001])
#                else:
#                    Sensors_mid2.append(['LargeCap',LargeCap_Sensor_startTime*0.001,550])


            LargeCap_Sensor_total_avaliable_time += LargeCap_Sensor_endTime - LargeCap_Sensor_startTime
            LargeCap_Sensor_endTime =0
            LargeCap_Sensor_startTime =0

        #find start and end time for Radio to calculate total avaliablity time
        if int(Large_Cap_Data[i][4])== 1 and LargeCap_Radio_startFlag == 0:
                LargeCap_Radio_startTime = float(Large_Cap_Data[i][1])
                LargeCap_Radio_startFlag =1
        if int(Large_Cap_Data[i][4])== 0 and i !=0 and LargeCap_Radio_startFlag == 1 :
                LargeCap_Radio_endTime = float(Large_Cap_Data[i][1])
                LargeCap_Radio_startFlag=0
        if (LargeCap_Radio_endTime and LargeCap_Radio_startTime):
            #print ("start time %f"%(LargeCap_Radio_startTime)+"end time %f"%(LargeCap_Radio_endTime))
            if(int(LargeCap_Radio_startTime*0.001) == int(LargeCap_Radio_endTime*0.001)):
                Radios.append(['LargeCap',LargeCap_Radio_startTime*0.001, (LargeCap_Radio_endTime*0.001)+1])
                LargeCap.append(['Radio', LargeCap_Radio_startTime*0.001, (LargeCap_Radio_endTime*0.001)+1])

            else:
                Radios.append(['LargeCap',LargeCap_Radio_startTime*0.001, LargeCap_Radio_endTime*0.001])
                LargeCap.append(['Radio', LargeCap_Radio_startTime*0.001, LargeCap_Radio_endTime*0.001])
#            if ((LargeCap_Radio_startTime*0.001 < 50)):
#                if ((LargeCap_Radio_endTime*0.001) < 50):
#                    Radios_start.append(['LargeCap',LargeCap_Radio_startTime*0.001, LargeCap_Radio_endTime*0.001])
#                else:
#                    Radios_start.append(['LargeCap',LargeCap_Radio_startTime*0.001, 50])
#            if ((LargeCap_Radio_endTime*0.001 >= 570)):
#                if ((LargeCap_Radio_startTime*0.001) >= 570):
#                    Radios_end.append(['LargeCap',LargeCap_Radio_startTime*0.001, LargeCap_Radio_endTime*0.001])
#                else:
#                    Radios_end.append(['LargeCap',570, LargeCap_Radio_endTime*0.001])
            ###############Radios_mid1#########
#            if ((LargeCap_Radio_startTime*0.001 <= 70)):
#                if ((LargeCap_Radio_endTime*0.001) >= 70):
#                    if ((LargeCap_Radio_endTime*0.001) <= 307):
#                        Radios_mid1.append(['LargeCap',70, LargeCap_Radio_endTime*0.001])
#                    else:
#                        Radios_mid1.append(['LargeCap',70,307])
#            if ((LargeCap_Radio_startTime*0.001 >= 70)and (LargeCap_Radio_startTime*0.001 < 307)):
#                if ((LargeCap_Radio_endTime*0.001) <= 307):
#                    Radios_mid1.append(['LargeCap',LargeCap_Radio_startTime*0.001, LargeCap_Radio_endTime*0.001])
#                else:
#                    Radios_mid1.append(['LargeCap',LargeCap_Radio_startTime*0.001,307])
            ###############Radios_mid2#########
#            if ((LargeCap_Radio_startTime*0.001 <= 311)):
#                if ((LargeCap_Radio_endTime*0.001) >= 311):
#                    if ((LargeCap_Radio_endTime*0.001) <= 550):
#                        Radios_mid2.append(['LargeCap',311, LargeCap_Radio_endTime*0.001])
#                    else:
#                        Radios_mid2.append(['LargeCap',311,550])
#            if ((LargeCap_Radio_startTime*0.001 >= 311)and (LargeCap_Radio_startTime*0.001 < 550)):
#                if ((LargeCap_Radio_endTime*0.001) <= 550):
#                    Radios_mid2.append(['LargeCap',LargeCap_Radio_startTime*0.001, LargeCap_Radio_endTime*0.001])
#                else:
#                    Radios_mid2.append(['LargeCap',LargeCap_Radio_startTime*0.001,550])

            LargeCap_Radio_total_avaliable_time += LargeCap_Radio_endTime - LargeCap_Radio_startTime
            LargeCap_Radio_endTime =0
            LargeCap_Radio_startTime =0


LargeCap_MCU_total_avaliable_time *=  0.001
LargeCap_Sensor_total_avaliable_time *=  0.001
LargeCap_Radio_total_avaliable_time *=  0.001
print ("LargeCap MCU total avaliable time is %f"%(LargeCap_MCU_total_avaliable_time)+" Seconds")
print ("LargeCap Sensor total avaliable time is %f"%(LargeCap_Sensor_total_avaliable_time)+" Seconds")
print ("LargeCap Radio total avaliable time is %f"%(LargeCap_Radio_total_avaliable_time)+" Seconds")

if len(Large_Cap_Data) >1 :
        print ("LargeCap MCU starts at %s"%Large_Cap_Data[1][1]+" ms")
############################################################################################################

for i in range(len(Slush_Cap_Data)):
        #find how many PK is sent
        if int(Slush_Cap_Data[i][6])== 1 and int(Slush_Cap_Data[i+2][6])== 0 and int(Slush_Cap_Data[i][4]) == 1:
                if float(Slush_Cap_Data[i+2][1]) - float(Slush_Cap_Data[i][1]) >0:
                        SlushCap_PKNB += 1
        #find how many sensor readings
        if int(Slush_Cap_Data[i][5]) == 1 and int(Slush_Cap_Data[i][3]) == 1:
                SlushCap_SamplesNB += 1
        #find start and end time for MCU to calculate total avaliablity time
        if int(Slush_Cap_Data[i][2])== 1 and SlushCap_MCU_startFlag == 0:
                SlushCap_MCU_startTime = float(Slush_Cap_Data[i][1])
                SlushCap_MCU_startFlag =1
        if int(Slush_Cap_Data[i][2])== 0 and i !=0 and SlushCap_MCU_startFlag == 1 :
                SlushCap_MCU_endTime = float(Slush_Cap_Data[i][1])
                SlushCap_MCU_startFlag=0
        if (SlushCap_MCU_endTime and SlushCap_MCU_startTime):
            #print ("start time %f"%(SlushCap_MCU_startTime)+"end time %f"%(SlushCap_MCU_endTime))
            if(int(SlushCap_MCU_startTime*0.001)==int(SlushCap_MCU_endTime*0.001)):
                MCUs.append(['SlushCap',SlushCap_MCU_startTime*0.001, (SlushCap_MCU_endTime*0.001)+1])
                SlushCap.append(['MCU', SlushCap_MCU_startTime*0.001, (SlushCap_MCU_endTime*0.001)+1])

            else:
                MCUs.append(['SlushCap',SlushCap_MCU_startTime*0.001, SlushCap_MCU_endTime*0.001])
                SlushCap.append(['MCU', SlushCap_MCU_startTime*0.001, SlushCap_MCU_endTime*0.001])

            SlushCap_MCU_total_avaliable_time += SlushCap_MCU_endTime - SlushCap_MCU_startTime
            SlushCap_MCU_endTime =0
            SlushCap_MCU_startTime =0

        #find start and end time for Sensor to calculate total avaliablity time
        if int(Slush_Cap_Data[i][3])== 1 and SlushCap_Sensor_startFlag == 0:
                SlushCap_Sensor_startTime = float(Slush_Cap_Data[i][1])
                SlushCap_Sensor_startFlag =1
        if int(Slush_Cap_Data[i][3])== 0 and i !=0 and SlushCap_Sensor_startFlag == 1 :
                SlushCap_Sensor_endTime = float(Slush_Cap_Data[i][1])
                SlushCap_Sensor_startFlag=0
        if (SlushCap_Sensor_endTime and SlushCap_Sensor_startTime):
            #print ("start time %f"%(SlushCap_Sensor_startTime)+"end time %f"%(SlushCap_Sensor_endTime))
            if(int(SlushCap_Sensor_startTime*0.001) ==int(SlushCap_Sensor_endTime*0.001)):
                Sensors.append(['SlushCap',SlushCap_Sensor_startTime*0.001, (SlushCap_Sensor_endTime*0.001)+1])
                SlushCap.append(['Sensor', SlushCap_Sensor_startTime*0.001, (SlushCap_Sensor_endTime*0.001)+1])

            else:
                Sensors.append(['SlushCap',SlushCap_Sensor_startTime*0.001, SlushCap_Sensor_endTime*0.001])
                SlushCap.append(['Sensor', SlushCap_Sensor_startTime*0.001, SlushCap_Sensor_endTime*0.001])

            SlushCap_Sensor_total_avaliable_time += SlushCap_Sensor_endTime - SlushCap_Sensor_startTime
            SlushCap_Sensor_endTime = 0
            SlushCap_Sensor_startTime = 0
            
        

        #find start and end time for Sensor to calculate total avaliablity time
        if int(Slush_Cap_Data[i][4])== 1 and SlushCap_Radio_startFlag == 0:
                SlushCap_Radio_startTime = float(Slush_Cap_Data[i][1])
                SlushCap_Radio_startFlag =1
        if int(Slush_Cap_Data[i][4])== 0 and i !=0 and SlushCap_Radio_startFlag == 1 :
                SlushCap_Radio_endTime = float(Slush_Cap_Data[i][1])
                SlushCap_Radio_startFlag=0
        if (SlushCap_Radio_endTime and SlushCap_Radio_startTime):
            #print ("start time %f"%(SlushCap_Radio_startTime)+"end time %f"%(SlushCap_Radio_endTime))
            if(int(SlushCap_Radio_startTime*0.001) == int (SlushCap_Radio_endTime*0.001)):
                Radios.append(['SlushCap',SlushCap_Radio_startTime*0.001, (SlushCap_Radio_endTime*0.001)+1])
                SlushCap.append(['Radio', SlushCap_Radio_startTime*0.001, (SlushCap_Radio_endTime*0.001)+1])

            else:
                Radios.append(['SlushCap',SlushCap_Radio_startTime*0.001, SlushCap_Radio_endTime*0.001])
                SlushCap.append(['Radio', SlushCap_Radio_startTime*0.001, SlushCap_Radio_endTime*0.001])
#            if ((SlushCap_Radio_startTime*0.001 < 50)):
#                if ((SlushCap_Radio_endTime*0.001) < 50):
#                    Radios_start.append(['SlushCap',SlushCap_Radio_startTime*0.001,SlushCap_Radio_endTime*0.001])
#                else:
#                    Radios_start.append(['SlushCap',SlushCap_Radio_startTime*0.001, 50])
#            if ((SlushCap_Radio_endTime*0.001 >= 570)):
#                if ((SlushCap_Radio_startTime*0.001) >= 570):
#                    Radios_end.append(['SlushCap',SlushCap_Radio_startTime*0.001,SlushCap_Radio_endTime*0.001])
#                else:
#                    Radios_end.append(['SlushCap',570, SlushCap_Radio_endTime*0.001])
            ##############Radios_mid1#################
#            if ((SlushCap_Radio_startTime*0.001 <= 70)):
#                if ((SlushCap_Radio_endTime*0.001) >= 70):
#                    if ((SlushCap_Radio_endTime*0.001) <= 307):
#                        Radios_mid1.append(['SlushCap',70, SlushCap_Radio_endTime*0.001])
#                    else:
#                        Radios_mid1.append(['SlushCap',70, 307])
#            if ((SlushCap_Radio_startTime*0.001 >= 70) and (SlushCap_Radio_startTime*0.001 < 307)):
#                if ((SlushCap_Radio_endTime*0.001) <= 307):
#                    Radios_mid1.append(['SlushCap',SlushCap_Radio_startTime*0.001, SlushCap_Radio_endTime*0.001])
#                else:
#                    Radios_mid1.append(['SlushCap',SlushCap_Radio_startTime*0.001,307])
            ##############Radios_mid2#################
#            if ((SlushCap_Radio_startTime*0.001 <= 311)):
#                if ((SlushCap_Radio_endTime*0.001) >= 311):
#                    if ((SlushCap_Radio_endTime*0.001) <= 550):
#                        Radios_mid2.append(['SlushCap',311, SlushCap_Radio_endTime*0.001])
#                    else:
#                        Radios_mid2.append(['SlushCap',311, 550])
#            if ((SlushCap_Radio_startTime*0.001 >= 311) and (SlushCap_Radio_startTime*0.001 < 550)):
#                if ((SlushCap_Radio_endTime*0.001) <= 550):
#                    Radios_mid2.append(['SlushCap',SlushCap_Radio_startTime*0.001, SlushCap_Radio_endTime*0.001])
#                else:
#                    Radios_mid2.append(['SlushCap',SlushCap_Radio_startTime*0.001,550])

            SlushCap_Radio_total_avaliable_time += SlushCap_Radio_endTime - SlushCap_Radio_startTime
            SlushCap_Radio_endTime = 0
            SlushCap_Radio_startTime = 0

SlushCap_MCU_total_avaliable_time *=  0.001
SlushCap_Sensor_total_avaliable_time *=  0.001
SlushCap_Radio_total_avaliable_time *=  0.001
#print ("SlushCap MCU total avaliable time is %d"%SlushCap_MCU_total_avaliable_time+" micro Seconds")
print ("SlushCap MCU total avaliable time is %f"%(SlushCap_MCU_total_avaliable_time)+" Seconds")
print ("SlushCap Sensor total avaliable time is %f"%(SlushCap_Sensor_total_avaliable_time)+" Seconds")
print ("SlushCap Radio total avaliable time is %f"%(SlushCap_Radio_total_avaliable_time)+" Seconds")
print ("SlushCap MCU starts at %s"%Slush_Cap_Data[1][1]+" ms")

###########################################################################################
for i in range(len(Small_Cap_Data)):
        #find how many PK is sent
        if int(Small_Cap_Data[i][6])== 1 and int(Small_Cap_Data[i+2][6])== 0 and int(Small_Cap_Data[i][4]) == 1 :
                if float(Small_Cap_Data[i+2][1]) - float(Small_Cap_Data[i][1]) > 0:
                        SmallCap_PKNB += 1
        #find how many sensor readings
        if int(Small_Cap_Data[i][5])== 1 and int(Small_Cap_Data[i][3])== 1:
                SmallCap_SamplesNB += 1
        #find start and end time for MCU to calculate total avaliablity time
        if int(Small_Cap_Data[i][2])== 1 and SmallCap_MCU_startFlag == 0:
                SmallCap_MCU_startTime = float(Small_Cap_Data[i][1])
                SmallCap_MCU_startFlag =1
        if int(Small_Cap_Data[i][2])== 0 and i !=0 and SmallCap_MCU_startFlag == 1 :
                SmallCap_MCU_endTime = float(Small_Cap_Data[i][1])
                SmallCap_MCU_startFlag=0
        if (SmallCap_MCU_endTime and SmallCap_MCU_startTime):
            #print ("start time %f"%(SmallCap_MCU_startTime)+"end time %f"%(SmallCap_MCU_endTime))
            if(int(SmallCap_MCU_startTime*0.001) == int(SmallCap_MCU_endTime*0.001)):
                MCUs.append(['SmallCap',SmallCap_MCU_startTime*0.001, (SmallCap_MCU_endTime*0.001)+1])
                SmallCap.append(['MCU', SmallCap_MCU_startTime*0.001, (SmallCap_MCU_endTime*0.001)+1])

            else:
                MCUs.append(['SmallCap',SmallCap_MCU_startTime*0.001, SmallCap_MCU_endTime*0.001])
                SmallCap.append(['MCU', SmallCap_MCU_startTime*0.001, SmallCap_MCU_endTime*0.001])
#            if ((SmallCap_MCU_startTime*0.001 < 50)):
#                if ((SmallCap_MCU_endTime*0.001) < 50):
#                    MCUs_start.append(['SmallCap',SmallCap_MCU_startTime*0.001, SmallCap_MCU_endTime*0.001])
#                else:
#                    MCUs_start.append(['SmallCap',SmallCap_MCU_startTime*0.001, 50])
#            if ((SmallCap_MCU_endTime*0.001 >= 570)):
#                if ((SmallCap_MCU_startTime*0.001) >= 570):
#                    MCUs_end.append(['SmallCap',SmallCap_MCU_startTime*0.001, SmallCap_MCU_endTime*0.001])
#                else:
#                    MCUs_end.append(['SmallCap',570, SmallCap_MCU_endTime*0.001])
            ###############MCUs_mid1###################
#            if ((SmallCap_MCU_startTime*0.001 <= 70)):
#                if ((SmallCap_MCU_endTime*0.001) >= 70):
#                    if((SmallCap_MCU_endTime*0.001) <= 307):
#                        MCUs_mid1.append(['SmallCap',70, SmallCap_MCU_endTime*0.001])
#                    else:
#                        MCUs_mid1.append(['SmallCap',70,307])
#            if ((SmallCap_MCU_startTime*0.001 >= 70) and (SmallCap_MCU_startTime*0.001<307)):
#                if ((SmallCap_MCU_endTime*0.001) <= 307):
#                    MCUs_mid1.append(['SmallCap',SmallCap_MCU_startTime*0.001,SmallCap_MCU_endTime*0.001])
#                else:
#                    MCUs_mid1.append(['SmallCap',SmallCap_MCU_startTime*0.001,307])
            ###############MCUs_mid2###################
#            if ((SmallCap_MCU_startTime*0.001 <= 311)):
#                if ((SmallCap_MCU_endTime*0.001) >= 311):
#                    if((SmallCap_MCU_endTime*0.001) <= 550):
#                        MCUs_mid2.append(['SmallCap',311, SmallCap_MCU_endTime*0.001])
#                    else:
#                        MCUs_mid2.append(['SmallCap',311,550])
#            if ((SmallCap_MCU_startTime*0.001 >=311) and (SmallCap_MCU_startTime*0.001<550)):
#                if ((SmallCap_MCU_endTime*0.001) <= 550):
#                    MCUs_mid2.append(['SmallCap',SmallCap_MCU_startTime*0.001,SmallCap_MCU_endTime*0.001])
#                else:
#                    MCUs_mid2.append(['SmallCap',SmallCap_MCU_startTime*0.001,550])

            SmallCap_MCU_total_avaliable_time += SmallCap_MCU_endTime - SmallCap_MCU_startTime
            SmallCap_MCU_endTime =0
            SmallCap_MCU_startTime =0

        #find start and end time for Sensor to calculate total avaliablity time
        if int(Small_Cap_Data[i][3])== 1 and SmallCap_Sensor_startFlag == 0:
                SmallCap_Sensor_startTime = float(Small_Cap_Data[i][1])
                SmallCap_Sensor_startFlag =1
        if int(Small_Cap_Data[i][3])== 0 and i !=0 and SmallCap_Sensor_startFlag == 1 :
                SmallCap_Sensor_endTime = float(Small_Cap_Data[i][1])
                SmallCap_Sensor_startFlag=0
        if (SmallCap_Sensor_endTime and SmallCap_Sensor_startTime):
            #print ("start time %f"%(SmallCap_Sensor_startTime)+"end time %f"%(SmallCap_Sensor_endTime))
            if(int(SmallCap_Sensor_startTime*0.001)== int(SmallCap_Sensor_endTime*0.001)):
                Sensors.append(['SmallCap',SmallCap_Sensor_startTime*0.001,(SmallCap_Sensor_endTime*0.001)+1])
                SmallCap.append(['Sensor', SmallCap_Sensor_startTime*0.001, (SmallCap_Sensor_endTime*0.001)+1])

            else:
                Sensors.append(['SmallCap',SmallCap_Sensor_startTime*0.001,SmallCap_Sensor_endTime*0.001])
                SmallCap.append(['Sensor', SmallCap_Sensor_startTime*0.001, SmallCap_Sensor_endTime*0.001])
            
#            if ((SmallCap_Sensor_startTime*0.001 < 50)):
#                if ((SmallCap_Sensor_endTime*0.001) < 50):
#                    Sensors_start.append(['SmallCap',SmallCap_Sensor_startTime*0.001,SmallCap_Sensor_endTime*0.001])
#                else:
#                    Sensors_start.append(['SmallCap',SmallCap_Sensor_startTime*0.001, 50])
#            if ((SmallCap_Sensor_endTime*0.001 >= 570)):
#                if ((SmallCap_Sensor_startTime*0.001) >= 570):
#                    Sensors_end.append(['SmallCap',SmallCap_Sensor_startTime*0.001,SmallCap_Sensor_endTime*0.001])
#                else:
#                    Sensors_end.append(['SmallCap',570, SmallCap_Sensor_endTime*0.001])
            ############Sensors_mid1#######################
#            if ((SmallCap_Sensor_startTime*0.001 <= 70)):
#                if ((SmallCap_Sensor_endTime*0.001) >= 70):
#                    if ((SmallCap_Sensor_endTime*0.001) <= 307):
#                        Sensors_mid1.append(['SmallCap',70, SmallCap_Sensor_endTime*0.001])
#                    else:
#                        Sensors_mid1.append(['SmallCap',70, 307])
#            if ((SmallCap_Sensor_startTime*0.001 >= 70) and (SmallCap_Sensor_startTime*0.001 < 307)):
#                if ((SmallCap_Sensor_endTime*0.001) <= 307):
#                    Sensors_mid1.append(['SmallCap',SmallCap_Sensor_startTime*0.001,SmallCap_Sensor_endTime*0.001])
#                else:
#                    Sensors_mid1.append(['SmallCap',SmallCap_Sensor_startTime*0.001,307])
            ############Sensors_mid2#######################
#            if ((SmallCap_Sensor_startTime*0.001 <= 311)):
#                if ((SmallCap_Sensor_endTime*0.001) >= 311):
#                    if ((SmallCap_Sensor_endTime*0.001) <= 550):
#                        Sensors_mid2.append(['SmallCap',311, SmallCap_Sensor_endTime*0.001])
#                    else:
#                        Sensors_mid2.append(['SmallCap',311, 550])
#            if ((SmallCap_Sensor_startTime*0.001 >= 311) and (SmallCap_Sensor_startTime*0.001 < 550)):
#                if ((SmallCap_Sensor_endTime*0.001) <= 550):
#                    Sensors_mid2.append(['SmallCap',SmallCap_Sensor_startTime*0.001,SmallCap_Sensor_endTime*0.001])
#                else:
#                    Sensors_mid2.append(['SmallCap',SmallCap_Sensor_startTime*0.001,550])


            SmallCap_Sensor_total_avaliable_time += SmallCap_Sensor_endTime - SmallCap_Sensor_startTime
            SmallCap_Sensor_endTime =0
            SmallCap_Sensor_startTime =0

        #find start and end time for Radio to calculate total avaliablity time
        if int(Small_Cap_Data[i][4])== 1 and SmallCap_Radio_startFlag == 0:
                SmallCap_Radio_startTime = float(Small_Cap_Data[i][1])
                SmallCap_Radio_startFlag =1
        if int(Small_Cap_Data[i][4])== 0 and i !=0 and SmallCap_Radio_startFlag == 1 :
                SmallCap_Radio_endTime = float(Small_Cap_Data[i][1])
                SmallCap_Radio_startFlag=0
        if (SmallCap_Radio_endTime and SmallCap_Radio_startTime):
            #print ("start time %f"%(SmallCap_Radio_startTime)+"end time %f"%(SmallCap_Radio_endTime))
            if(int(SmallCap_Radio_startTime*0.001) == int (SmallCap_Radio_endTime*0.001)):
                Radios.append(['SmallCap',SmallCap_Radio_startTime*0.001,(SmallCap_Radio_endTime*0.001)+1])
                SmallCap.append(['Radio', SmallCap_Radio_startTime*0.001, (SmallCap_Radio_endTime*0.001)+1])

            else:
                Radios.append(['SmallCap',SmallCap_Radio_startTime*0.001,SmallCap_Radio_endTime*0.001])
                SmallCap.append(['Radio', SmallCap_Radio_startTime*0.001, SmallCap_Radio_endTime*0.001])
#            if ((SmallCap_Radio_startTime*0.001 < 50)):
#                if ((SmallCap_Radio_endTime*0.001) < 50):
#                    Radios_start.append(['SmallCap',SmallCap_Radio_startTime*0.001,SmallCap_Radio_endTime*0.001])
#                else:
#                    Radios_start.append(['SmallCap',SmallCap_Radio_startTime*0.001, 50])
#            if ((SmallCap_Radio_endTime*0.001 >= 570)):
#                if ((SmallCap_Radio_startTime*0.001) >= 570):
#                    Radios_end.append(['SmallCap',SmallCap_Radio_startTime*0.001,SmallCap_Radio_endTime*0.001])
#                else:
#                    Radios_end.append(['SmallCap',570, SmallCap_Radio_endTime*0.001])
            ###############Radios_mid1##############
#            if ((SmallCap_Radio_startTime*0.001 <= 70)):
#                if ((SmallCap_Radio_endTime*0.001) >= 70):
#                    if ((SmallCap_Radio_endTime*0.001) <= 307):
#                        Radios_mid1.append(['SmallCap',70, SmallCap_Radio_endTime*0.001])
#                    else:
#                        Radios_mid1.append(['SmallCap',70, 307])
#            if ((SmallCap_Radio_startTime*0.001 >= 70) and (SmallCap_Radio_startTime*0.001 < 307)):
#                if ((SmallCap_Radio_endTime*0.001) <= 307):
#                    Radios_mid1.append(['SmallCap',SmallCap_Radio_startTime*0.001,SmallCap_Radio_endTime*0.001])
#                else:
#                    Radios_mid1.append(['SmallCap',SmallCap_Radio_startTime*0.001,307])
            ###############Radios_mid2##############
#            if ((SmallCap_Radio_startTime*0.001 <= 311)):
#                if ((SmallCap_Radio_endTime*0.001) >= 311):
#                    if ((SmallCap_Radio_endTime*0.001) <= 550):
#                        Radios_mid2.append(['SmallCap',311, SmallCap_Radio_endTime*0.001])
#                    else:
#                        Radios_mid2.append(['SmallCap',311, 550])
#            if ((SmallCap_Radio_startTime*0.001 >= 311) and (SmallCap_Radio_startTime*0.001 < 550)):
#                if ((SmallCap_Radio_endTime*0.001) <= 550):
#                    Radios_mid2.append(['SmallCap',SmallCap_Radio_startTime*0.001,SmallCap_Radio_endTime*0.001])
#                else:
#                    Radios_mid2.append(['SmallCap',SmallCap_Radio_startTime*0.001,550])

            SmallCap_Radio_total_avaliable_time += SmallCap_Radio_endTime - SmallCap_Radio_startTime
            SmallCap_Radio_endTime =0
            SmallCap_Radio_startTime =0


SmallCap_MCU_total_avaliable_time *=  0.001
SmallCap_Sensor_total_avaliable_time *=  0.001
SmallCap_Radio_total_avaliable_time *=  0.001
print ("SmallCap MCU total avaliable time is %f"%(SmallCap_MCU_total_avaliable_time)+" Seconds")
print ("SmallCap Sensor total avaliable time is %f"%(SmallCap_Sensor_total_avaliable_time)+" Seconds")
print ("SmallCap Radio total avaliable time is %f"%(SmallCap_Radio_total_avaliable_time)+" Seconds")
if len(Small_Cap_Data) >1 :
        print ("SmallCap MCU starts at %s"%Small_Cap_Data[1][1]+" ms")
        
###############################################################################################
for i in range(len(Reconfig_Cap_Data)):
        #find how many PK is sent
        if int(Reconfig_Cap_Data[i][6])== 1 and int(Reconfig_Cap_Data[i+2][6])== 0 and int(Reconfig_Cap_Data[i][4]) == 1 :
                if float(Reconfig_Cap_Data[i+2][1]) - float(Reconfig_Cap_Data[i][1]) >2:
                        Reconfig_Cap_PKNB += 1
        #find how many sensor readings
        if int(Reconfig_Cap_Data[i][5]) == 1 and int(Reconfig_Cap_Data[i][3])== 1:
                Reconfig_Cap_SamplesNB += 1
        #find start and end time for MCU to calculate total avaliablity time
        if int(Reconfig_Cap_Data[i][2])== 1 and Reconfig_Cap_MCU_startFlag == 0:
                Reconfig_Cap_MCU_startTime = float(Reconfig_Cap_Data[i][1])
                Reconfig_Cap_MCU_startFlag =1
        if int(Reconfig_Cap_Data[i][2])== 0 and i !=0 and Reconfig_Cap_MCU_startFlag == 1 :
                Reconfig_Cap_MCU_endTime = float(Reconfig_Cap_Data[i][1])
                Reconfig_Cap_MCU_startFlag=0
        if (Reconfig_Cap_MCU_endTime and Reconfig_Cap_MCU_startTime):
            #print ("start time %f"%(Reconfig_Cap_MCU_startTime)+"end time %f"%(Reconfig_Cap_MCU_endTime))
            if (int(Reconfig_Cap_MCU_startTime*0.001)== int(Reconfig_Cap_MCU_endTime*0.001)):
                MCUs.append(['ReconfigCaps',Reconfig_Cap_MCU_startTime*0.001, (Reconfig_Cap_MCU_endTime*0.001)+1])
                ReconfigCap.append(['MCU',Reconfig_Cap_MCU_startTime*0.001, (Reconfig_Cap_MCU_endTime*0.001)+1])

            else:
                MCUs.append(['ReconfigCaps',Reconfig_Cap_MCU_startTime*0.001, Reconfig_Cap_MCU_endTime*0.001])
                ReconfigCap.append(['MCU',Reconfig_Cap_MCU_startTime*0.001, Reconfig_Cap_MCU_endTime*0.001])


            Reconfig_Cap_MCU_total_avaliable_time += Reconfig_Cap_MCU_endTime - Reconfig_Cap_MCU_startTime
            Reconfig_Cap_MCU_endTime =0
            Reconfig_Cap_MCU_startTime =0

        #find start and end time for Sensor to calculate total avaliablity time
        if int(Reconfig_Cap_Data[i][3])== 1 and Reconfig_Cap_Sensor_startFlag == 0:
                Reconfig_Cap_Sensor_startTime = float(Reconfig_Cap_Data[i][1])
                Reconfig_Cap_Sensor_startFlag =1
        if int(Reconfig_Cap_Data[i][3])== 0 and i !=0 and Reconfig_Cap_Sensor_startFlag == 1 :
                Reconfig_Cap_Sensor_endTime = float(Reconfig_Cap_Data[i][1])
                Reconfig_Cap_Sensor_startFlag=0
        if (Reconfig_Cap_Sensor_endTime and Reconfig_Cap_Sensor_startTime):
            #print ("start time %f"%(Reconfig_Cap_Sensor_startTime)+"end time %f"%(Reconfig_Cap_Sensor_endTime))
            if(int(Reconfig_Cap_Sensor_startTime*0.001) == int(Reconfig_Cap_Sensor_endTime*0.001)):
                Sensors.append(['ReconfigCaps',Reconfig_Cap_Sensor_startTime*0.001,(Reconfig_Cap_Sensor_endTime*0.001)+1])
                ReconfigCap.append(['Sensor',Reconfig_Cap_Sensor_startTime*0.001,(Reconfig_Cap_Sensor_endTime*0.001)+1])

            else:
                Sensors.append(['ReconfigCaps',Reconfig_Cap_Sensor_startTime*0.001,Reconfig_Cap_Sensor_endTime*0.001])
                ReconfigCap.append(['Sensor',Reconfig_Cap_Sensor_startTime*0.001,Reconfig_Cap_Sensor_endTime*0.001])

            Reconfig_Cap_Sensor_total_avaliable_time += Reconfig_Cap_Sensor_endTime - Reconfig_Cap_Sensor_startTime
            Reconfig_Cap_Sensor_endTime =0
            Reconfig_Cap_Sensor_startTime =0

        #find start and end time for Radio to calculate total avaliablity time
        if int(Reconfig_Cap_Data[i][4])== 1 and Reconfig_Cap_Radio_startFlag == 0:
                Reconfig_Cap_Radio_startTime = float(Reconfig_Cap_Data[i][1])
                Reconfig_Cap_Radio_startFlag =1
        if int(Reconfig_Cap_Data[i][4])== 0 and i !=0 and Reconfig_Cap_Radio_startFlag == 1 :
                Reconfig_Cap_Radio_endTime = float(Reconfig_Cap_Data[i][1])
                Reconfig_Cap_Radio_startFlag=0
        if (Reconfig_Cap_Radio_endTime and Reconfig_Cap_Radio_startTime):
            #print ("start time %f"%(Reconfig_Cap_Radio_startTime)+"end time %f"%(Reconfig_Cap_Radio_endTime))
            if(int(Reconfig_Cap_Radio_startTime*0.001) == int(Reconfig_Cap_Radio_endTime*0.001)):
                Radios.append(['ReconfigCaps',Reconfig_Cap_Radio_startTime*0.001,(Reconfig_Cap_Radio_endTime*0.001)+1])
                ReconfigCap.append(['Radio',Reconfig_Cap_Radio_startTime*0.001,(Reconfig_Cap_Radio_endTime*0.001)+1])

            else:
                Radios.append(['ReconfigCaps',Reconfig_Cap_Radio_startTime*0.001,Reconfig_Cap_Radio_endTime*0.001])
                ReconfigCap.append(['Radio',Reconfig_Cap_Radio_startTime*0.001,Reconfig_Cap_Radio_endTime*0.001])
            
            Reconfig_Cap_Radio_total_avaliable_time += Reconfig_Cap_Radio_endTime - Reconfig_Cap_Radio_startTime
            Reconfig_Cap_Radio_endTime =0
            Reconfig_Cap_Radio_startTime =0


Reconfig_Cap_MCU_total_avaliable_time *=  0.001
Reconfig_Cap_Sensor_total_avaliable_time *=  0.001
Reconfig_Cap_Radio_total_avaliable_time *=  0.001
print ("ReconfigCap MCU total avaliable time is %f"%(Reconfig_Cap_MCU_total_avaliable_time)+" Seconds")
print ("ReconfigCap Sensor total avaliable time is %f"%(Reconfig_Cap_Sensor_total_avaliable_time)+" Seconds")
print ("ReconfigCap Radio total avaliable time is %f"%(Reconfig_Cap_Radio_total_avaliable_time)+" Seconds")
if len(Reconfig_Cap_Data) >1 :
        print ("ReconfigCap MCU starts at %s"%Reconfig_Cap_Data[1][1]+" ms")


#################################################################################################
print ("LargeCap samples# %d"%LargeCap_SamplesNB)
print ("LargeCap PK# %d"%LargeCap_PKNB)

print ("SlushCap samples# %d"%SlushCap_SamplesNB)
print ("SlushCap PK# %d"%SlushCap_PKNB)

print ("SmallCap samples# %d"%SmallCap_SamplesNB)
print ("SmallCap PK# %d"%SmallCap_PKNB)


print ("ReconfigCap samples# %d"%Reconfig_Cap_SamplesNB)
print ("ReconfigCap PK# %d"%Reconfig_Cap_PKNB)
####################################################

with open(outputfile1, 'w') as File1:
	writer = csv.writer(File1)
	writer.writerows(MCUs)

File1.close()


with open(outputfile2, 'w') as File2:
	writer = csv.writer(File2)
	writer.writerows(Sensors)

File2.close()

with open(outputfile3, 'w') as File3:
	writer = csv.writer(File3)
	writer.writerows(Radios)

File3.close()


with open(outputfile4, 'w') as File4:
	writer = csv.writer(File4)
	writer.writerows(LargeCap)

File4.close()

with open(outputfile5, 'w') as File5:
	writer = csv.writer(File5)
	writer.writerows(SlushCap)

File5.close()

with open(outputfile6, 'w') as File6:
	writer = csv.writer(File6)
	writer.writerows(SmallCap)

File6.close()
#
with open(outputfile7, 'w') as File7:
	writer = csv.writer(File7)
	writer.writerows(ReconfigCap)

File7.close()
#
#with open(outputfile8, 'w') as File8:
#	writer = csv.writer(File8)
#	writer.writerows(Sensors_end)
#
#File8.close()
#
#with open(outputfile9, 'w') as File9:
#	writer = csv.writer(File9)
#	writer.writerows(Sensors_mid1)
#
#File9.close()
#
#with open(outputfile10, 'w') as File10:
#	writer = csv.writer(File10)
#	writer.writerows(Radios_start)
#
#File10.close()
#
#with open(outputfile11, 'w') as File11:
#	writer = csv.writer(File11)
#	writer.writerows(Radios_end)
#
#File11.close()
#
#
#with open(outputfile12, 'w') as File12:
#	writer = csv.writer(File12)
#	writer.writerows(Radios_mid1)
#
#File12.close()
#
#with open(outputfile13, 'w') as File13:
#	writer = csv.writer(File13)
#	writer.writerows(MCUs_mid2)
#
#File13.close()
#
#with open(outputfile14, 'w') as File14:
#	writer = csv.writer(File14)
#	writer.writerows(Sensors_mid2)
#
#File14.close()
#
#with open(outputfile15, 'w') as File15:
#	writer = csv.writer(File15)
#	writer.writerows(Radios_mid2)
#
#File15.close()
