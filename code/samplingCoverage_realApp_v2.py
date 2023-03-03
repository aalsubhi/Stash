import csv
import getopt, sys, os
from datetime import datetime
import numpy as np
# read commandline arguments, first
fullCmdArguments = sys.argv
# - further arguments
argumentList = fullCmdArguments[1:]
BS_Data_file= argumentList[0]

LargeCap_Data_file = argumentList[1]
SlushCap_Data_file = argumentList[2]
SmallCap_Data_file = argumentList[3]
ReconfigCap_Data_file = argumentList[4]



def merge_intervals(intervals):
    starts = intervals[:,0]
    ends = np.maximum.accumulate(intervals[:,1])
    valid = np.zeros(len(intervals) + 1, dtype=np.bool)
    valid[0] = True
    valid[-1] = True
    valid[1:-1] = starts[1:] >= ends[:-1]
    return np.vstack((starts[:][valid[:-1]], ends[:][valid[1:]])).T

class Solution:
   def solve(self, intervals):
      intervals.sort()
      ans = []
      for s, e in intervals:
         if ans and s <= ans[-1][1]:
            ans[-1][1] = max(ans[-1][1], e)
         else:
            ans.append([s, e])
      return ans

with open(BS_Data_file) as _file:
    csv_reader= csv.reader(_file, delimiter=',')
    BS_Data = list(csv_reader)


with open(SmallCap_Data_file) as _file:
    csv_reader= csv.reader(_file, delimiter=',')
    SmallCap_Data = list(csv_reader)


with open(LargeCap_Data_file) as _file:
    csv_reader= csv.reader(_file, delimiter=',')
    LargeCap_Data = list(csv_reader)

with open(SlushCap_Data_file) as _file:
    csv_reader= csv.reader(_file, delimiter=',')
    SlushCap_Data = list(csv_reader)
    

with open(ReconfigCap_Data_file) as _file:
    csv_reader= csv.reader(_file, delimiter=',')
    ReconfigCap_Data = list(csv_reader)


SmallCap_EmulationStatTime = datetime.strptime(SmallCap_Data[0][0],"%Y-%m-%d_%I-%M-%S_%p")
LargeCap_EmulationStatTime = datetime.strptime(LargeCap_Data[0][0],"%Y-%m-%d_%I-%M-%S_%p")
SlushCap_EmulationStatTime = datetime.strptime(SlushCap_Data[0][0],"%Y-%m-%d_%I-%M-%S_%p")
ReconfigCap_EmulationStatTime = datetime.strptime(ReconfigCap_Data[0][0],"%Y-%m-%d_%I-%M-%S_%p")


print(SmallCap_EmulationStatTime)
print(LargeCap_EmulationStatTime)
print(SlushCap_EmulationStatTime)
print(ReconfigCap_EmulationStatTime)


SmallCap_samples_coverage= []
LargeCap_samples_coverage= []
SlushCap_samples_coverage= []
ReconfigCap_samples_coverage= []


for i in range(len(BS_Data)):
    if BS_Data[i][1]== 'SmallCap':
        RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S.%f_%p") #%Y-%m-%d_%I-%M-%S.%f_%p
        # RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S_%p")
        Endtime_period = (RTime - SmallCap_EmulationStatTime).seconds
        SmallCap_samples_coverage.append([Endtime_period,Endtime_period+2])
#        print("SmallCp")
#        print(Endtime_period)
        Totaltime = 0
#        if (int(BS_Data[i][2])<7):
#            LastIndex = (int(BS_Data[i][2])*2)
#
#        else:
#            LastIndex=13
        LastIndex=16
        if (int(BS_Data[i][3])>2):
            timeStamp = Endtime_period - (int(BS_Data[i][3])+6) # it takes 9.540s for the Accel to fires the first interupt after rebooting
            SmallCap_samples_coverage.append([timeStamp,timeStamp+2])
        else:
            timeStamp = Endtime_period- (int(BS_Data[i][3]))
            SmallCap_samples_coverage.append([timeStamp,timeStamp+2])
        j=5
        while(j<=LastIndex):
            if (int(BS_Data[i][j])>2):
                timeStamp -= (int(BS_Data[i][j])+6)
            else:
                timeStamp -= (int(BS_Data[i][j]))
            if(timeStamp >= 0):
                SmallCap_samples_coverage.append([timeStamp,timeStamp+2])
            j=j+2






for i in range(len(BS_Data)):
    if BS_Data[i][1]== 'LargeCap':

        RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S.%f_%p")
        # RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S_%p")
        Endtime_period = (RTime - LargeCap_EmulationStatTime).seconds
        LargeCap_samples_coverage.append([Endtime_period,Endtime_period-2])
        #print(Endtime_period)
        Totaltime = 0
#        if (int(BS_Data[i][2])<7):
#            LastIndex = (int(BS_Data[i][2])*2)
#        else:
#            LastIndex=13
        LastIndex=16
        if (int(BS_Data[i][3])>2):
            timeStamp = Endtime_period - (int(BS_Data[i][3])+6) # it takes 9.540s for the Accel to fires the first interuupt after rebooting
            LargeCap_samples_coverage.append([timeStamp,timeStamp+2])
        else:
            timeStamp = Endtime_period- (int(BS_Data[i][3]))
            LargeCap_samples_coverage.append([timeStamp,timeStamp+2])
        j=5
        while(j<=LastIndex):
            if (int(BS_Data[i][j])>2):
                timeStamp -= (int(BS_Data[i][j])+6)
            else:
                timeStamp -= (int(BS_Data[i][j]))
            if(timeStamp >=0):
                LargeCap_samples_coverage.append([timeStamp,timeStamp+2])
            #print(timeStamp)
            j=j+2

for i in range(len(BS_Data)):
    if BS_Data[i][1]== 'Stash':
        RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S.%f_%p")
        # RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S_%p")
        Endtime_period = (RTime - SlushCap_EmulationStatTime).seconds
        SlushCap_samples_coverage.append([Endtime_period,Endtime_period+2])
        #print(Endtime_period)
        Totaltime = 0
#        if (int(BS_Data[i][2])<7):
#            LastIndex = (int(BS_Data[i][2])*2)
#        else:
#            LastIndex=13
        LastIndex=16
        if (int(BS_Data[i][3])>2):
            timeStamp = Endtime_period - (int(BS_Data[i][3])+6) # it takes 9.540s for the Accel to fires the first interuupt after rebooting
            SlushCap_samples_coverage.append([timeStamp,timeStamp+2])
            
        else:
            timeStamp = Endtime_period- (int(BS_Data[i][3]))
            SlushCap_samples_coverage.append([timeStamp,timeStamp+2])
        j=5
        while(j<=LastIndex):
            if (int(BS_Data[i][j])>2):
                timeStamp -= (int(BS_Data[i][j])+6)
            else:
                timeStamp -= (int(BS_Data[i][j]))
            if(timeStamp >= 0):
                SlushCap_samples_coverage.append([timeStamp,timeStamp+2])
            #print(timeStamp)
            j=j+2

for i in range(len(BS_Data)):
    if BS_Data[i][1]== 'ReconfigCap':
        RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S.%f_%p")
        # RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S_%p")
        Endtime_period = (RTime - ReconfigCap_EmulationStatTime).seconds
        ReconfigCap_samples_coverage.append([Endtime_period,Endtime_period+2])
        #print(Endtime_period)
        Totaltime = 0
#        if (int(BS_Data[i][2])<7):
#            LastIndex = (int(BS_Data[i][2])*2)
#        else:
#            LastIndex=13
        LastIndex=16
        if (int(BS_Data[i][3])>2):
            timeStamp = Endtime_period - (int(BS_Data[i][3])+6) # it takes 9.540s for the Accel to fires the first interuupt after rebooting
            ReconfigCap_samples_coverage.append([timeStamp,timeStamp+2])
            
        else:
            timeStamp = Endtime_period- (int(BS_Data[i][3]))
            ReconfigCap_samples_coverage.append([timeStamp,timeStamp+2])
        j=5
        while(j<=LastIndex):
            if (int(BS_Data[i][j])>2):
                timeStamp -= (int(BS_Data[i][j])+6)
            else:
                timeStamp -= (int(BS_Data[i][j]))
            if(timeStamp >= 0):
                ReconfigCap_samples_coverage.append([timeStamp,timeStamp+2])
            #print(timeStamp)
            j=j+2




print(SmallCap_samples_coverage)
print("/////////////////////////")
print(LargeCap_samples_coverage)
print("/////////////////////////")
print(SlushCap_samples_coverage)
print("/////////////////////////")
print(ReconfigCap_samples_coverage)
print("/////////////////////////")
ob = Solution()
SmallCap_samples_coverage_merged_intervals = ob.solve(SmallCap_samples_coverage) #sort and merge intervals
#print(SmallCap_samples_coverage_merged_intervals)
SmallCap_coverage_time =0
for i in range(len(SmallCap_samples_coverage_merged_intervals)):
    SmallCap_coverage_time += (SmallCap_samples_coverage_merged_intervals[i][1]-SmallCap_samples_coverage_merged_intervals[i][0])
print("SmallCap covered ")
print(SmallCap_coverage_time)
print("seconds")
Small_coverage_percentage = (float(SmallCap_coverage_time)/1200) *100
print(Small_coverage_percentage, "%")



LargeCap_samples_coverage_merged_intervals = ob.solve(LargeCap_samples_coverage) #sort and merge intervals
#print(LargeCap_samples_coverage_merged_intervals)
LargeCap_coverage_time =0
for i in range(len(LargeCap_samples_coverage_merged_intervals)):
    LargeCap_coverage_time += (LargeCap_samples_coverage_merged_intervals[i][1]-LargeCap_samples_coverage_merged_intervals[i][0])
print("largeCap covered ")
print(LargeCap_coverage_time)
print("seconds")
LargeCap_coverage_percentage = (float(LargeCap_coverage_time)/1200) *100
print(LargeCap_coverage_percentage,"%")



SlushCap_samples_coverage_merged_intervals = ob.solve(SlushCap_samples_coverage) #sort and merge intervals
#print(SlushCap_samples_coverage_merged_intervals)
SlushCap_coverage_time =0
for i in range(len(SlushCap_samples_coverage_merged_intervals)):
    SlushCap_coverage_time += (SlushCap_samples_coverage_merged_intervals[i][1]-SlushCap_samples_coverage_merged_intervals[i][0])
print("SlushCap covered ")
print(SlushCap_coverage_time)
print("seconds")
SlushCap_coverage_percentage = (float(SlushCap_coverage_time)/1200) *100
print( SlushCap_coverage_percentage,"%")


ReconfigCap_samples_coverage_merged_intervals = ob.solve(ReconfigCap_samples_coverage) #sort and merge intervals
#print(SlushCap_samples_coverage_merged_intervals)
ReconfigCap_coverage_time =0
for i in range(len(ReconfigCap_samples_coverage_merged_intervals)):
    ReconfigCap_coverage_time += (ReconfigCap_samples_coverage_merged_intervals[i][1]-ReconfigCap_samples_coverage_merged_intervals[i][0])
print("ReconfigCap covered ")
print(ReconfigCap_coverage_time)
print("seconds")
ReconfigCap_coverage_percentage = (float(ReconfigCap_coverage_time)/1200) *100
print( ReconfigCap_coverage_percentage,"%")
