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
REconfigCap_Data_file = argumentList[4]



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
    
with open(REconfigCap_Data_file) as _file:
    csv_reader= csv.reader(_file, delimiter=',')
    ReconfigCap_Data = list(csv_reader)


SmallCap_EmulationStatTime = datetime.strptime(SmallCap_Data[0][0],"%Y-%m-%d_%I-%M-%S_%p")
LargeCap_EmulationStatTime = datetime.strptime(LargeCap_Data[0][0],"%Y-%m-%d_%I-%M-%S_%p")
SlushCap_EmulationStatTime = datetime.strptime(SlushCap_Data[0][0],"%Y-%m-%d_%I-%M-%S_%p")
ReconfigCap_EmulationStatTime = datetime.strptime(ReconfigCap_Data[0][0],"%Y-%m-%d_%I-%M-%S_%p")

print(SmallCap_EmulationStatTime)
print(LargeCap_EmulationStatTime)
print(SlushCap_EmulationStatTime)
print(ReconfigCap_EmulationStatTime )



SmallCap_samples_coverage= []
LargeCap_samples_coverage= []
SlushCap_samples_coverage= []
ReconfigCap_samples_coverage= []


for i in range(len(BS_Data)):
    if BS_Data[i][1]== "SmallCap":
        print("---------small--------------")
        RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S.%f_%p") #%Y-%m-%d_%I-%M-%S.%f_%p
        # RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S_%p")
        Endtime_period = (RTime - SmallCap_EmulationStatTime).seconds
        SmallCap_samples_coverage.append([Endtime_period,Endtime_period+10])
        print(Endtime_period)
        Totaltime = 0
        if (int(BS_Data[i][2])<6):
            LastIndex = int(BS_Data[i][2])*2
        else:
            LastIndex=12
        j=4
        timeStamp = Endtime_period
        while(j<=LastIndex):
            print("BS_data")
            print(int(BS_Data[i][j]))
            #hybird#############
            if(int(BS_Data[i][j]) == 25 and timeStamp <= 750):
                timeStamp -= (int(BS_Data[i][j])-7)*10
            elif(int(BS_Data[i][j]) == 25 and timeStamp >750):
                timeStamp -= (int(BS_Data[i][j])+12)
            #############
            else:
                timeStamp -= (int(BS_Data[i][j]))*10
            if(timeStamp>0):
                SmallCap_samples_coverage.append([timeStamp,timeStamp+10])
            print("timeStamp")
            print(timeStamp)
            j=j+2

        print("------------------------")




for i in range(len(BS_Data)):
    if BS_Data[i][1]== 'LargeCap':
        print("---------large--------------")
        RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S.%f_%p")
        # RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S_%p")
        Endtime_period = (RTime - LargeCap_EmulationStatTime).seconds
        LargeCap_samples_coverage.append([Endtime_period,Endtime_period+10])
        print(Endtime_period)
        Totaltime = 0
        if (int(BS_Data[i][2])<6):
            LastIndex = int(BS_Data[i][2])*2
        else:
            LastIndex=12
        j=4
        timeStamp = Endtime_period
        while(j<=LastIndex):
            print(int(BS_Data[i][j]))
            if(int(BS_Data[i][j]) >1):
                timeStamp -= (int(BS_Data[i][j])-9)*10
            else:
                timeStamp -= (int(BS_Data[i][j])*10)
            if(timeStamp>0):
                LargeCap_samples_coverage.append([timeStamp,timeStamp+10])
            print(timeStamp)
            j=j+2
        print("------------------------")

for i in range(len(BS_Data)):
    if BS_Data[i][1]== 'Stash':
        print("---------slush--------------")
        RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S.%f_%p")
        # RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S_%p")
        Endtime_period = (RTime - SlushCap_EmulationStatTime).seconds
        SlushCap_samples_coverage.append([Endtime_period,Endtime_period+10])
        print(Endtime_period)
        Totaltime = 0
        if (int(BS_Data[i][2])<6):
            LastIndex = int(BS_Data[i][2])*2
        else:
            LastIndex=12
        j=4
        timeStamp = Endtime_period
        while(j<=LastIndex):
            print(int(BS_Data[i][j]))
            if(int(BS_Data[i][j]) >1):
                timeStamp -= ((int(BS_Data[i][j])-2))*10
            else:
                timeStamp -= (int(BS_Data[i][j])*10)
            if(timeStamp>0):
                SlushCap_samples_coverage.append([timeStamp,timeStamp+10])
            print(timeStamp)
            j=j+2

        print("------------------------")
        
for i in range(len(BS_Data)):
    if BS_Data[i][1]== 'ReconfigCap':
        print("---------Reconfig--------------")
        RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S.%f_%p")
        # RTime = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S_%p")
        Endtime_period = (RTime - ReconfigCap_EmulationStatTime).seconds
        ReconfigCap_samples_coverage.append([Endtime_period,Endtime_period+10])
        print(Endtime_period)
        Totaltime = 0
        if (int(BS_Data[i][2])<6):
            LastIndex = int(BS_Data[i][2])*2
        else:
            LastIndex=12
        j=4
        timeStamp = Endtime_period
        while(j<=LastIndex):
            print(int(BS_Data[i][j]))
            if(int(BS_Data[i][j]) >1):
                timeStamp -= ((int(BS_Data[i][j])-2))*10
            else:
                timeStamp -= (int(BS_Data[i][j])*10)
            if(timeStamp>0):
                ReconfigCap_samples_coverage.append([timeStamp,timeStamp+10])
            print(timeStamp)
            j=j+2

        print("------------------------")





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
print(SmallCap_samples_coverage_merged_intervals)
SmallCap_coverage_time =0
for i in range(len(SmallCap_samples_coverage_merged_intervals)):
    SmallCap_coverage_time += (SmallCap_samples_coverage_merged_intervals[i][1]-SmallCap_samples_coverage_merged_intervals[i][0])
print("SmallCap covered ")
print(SmallCap_coverage_time)
print("seconds")



LargeCap_samples_coverage_merged_intervals = ob.solve(LargeCap_samples_coverage) #sort and merge intervals
print(LargeCap_samples_coverage_merged_intervals)
LargeCap_coverage_time =0
for i in range(len(LargeCap_samples_coverage_merged_intervals)):
    LargeCap_coverage_time += (LargeCap_samples_coverage_merged_intervals[i][1]-LargeCap_samples_coverage_merged_intervals[i][0])
print("largeCap covered ")
print(LargeCap_coverage_time)
print("seconds")


SlushCap_samples_coverage_merged_intervals = ob.solve(SlushCap_samples_coverage) #sort and merge intervals
print(SlushCap_samples_coverage_merged_intervals)
SlushCap_coverage_time =0
for i in range(len(SlushCap_samples_coverage_merged_intervals)):
    SlushCap_coverage_time += (SlushCap_samples_coverage_merged_intervals[i][1]-SlushCap_samples_coverage_merged_intervals[i][0])
print("SlushCap covered ")
print(SlushCap_coverage_time)
print("seconds")



ReconfigCap_samples_coverage_merged_intervals = ob.solve(ReconfigCap_samples_coverage) #sort and merge intervals
print(ReconfigCap_samples_coverage_merged_intervals)
ReconfigCap_coverage_time =0
for i in range(len(ReconfigCap_samples_coverage_merged_intervals)):
    ReconfigCap_coverage_time += (ReconfigCap_samples_coverage_merged_intervals[i][1]-ReconfigCap_samples_coverage_merged_intervals[i][0])
print("ReconfigCap covered ")
print(ReconfigCap_coverage_time)
print("seconds")
