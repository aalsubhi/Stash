import csv
import getopt, sys, os
from datetime import datetime
import numpy as np
from datetime import timedelta

# read commandline arguments, first
fullCmdArguments = sys.argv
# - further arguments
argumentList = fullCmdArguments[1:]
BS_Data_file= argumentList[0]

LargeCap_Data_file = argumentList[1]
SlushCap_Data_file = argumentList[2]
SmallCap_Data_file = argumentList[3]
REconfigCap_Data_file = argumentList[4]
time_duration =2 #realapp
n_sample = 8 # realapp


#time_duration =10  #controledapp
#n_sample = 6 # controlledapp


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


print("---------small--------------")
for i in range(len(BS_Data)):
    if BS_Data[i][1]== 'SmallCap':
        BS_time = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S.%f_%p") #%Y-%m-%d_%I-%M-%S.%f_%p
        print(BS_time)
        for k in range(len(SmallCap_Data)):
            if (int(SmallCap_Data[k][4])==1 and int(SmallCap_Data[k][6]) ==1 ):
                sensorTime = datetime.strptime(SmallCap_Data[k][0],"%Y-%m-%d_%I-%M-%S_%p")
                if (BS_time >= (sensorTime+ timedelta(seconds = 10))):
                    l = k
                    sample=1
                    while (l > 0 and sample <= n_sample):
                        if (int(SmallCap_Data[l][3])==1 and int(SmallCap_Data[l][5]) ==1 ): #sample
                            timeStamp = float(SmallCap_Data[l][1])/1000
                            SmallCap_samples_coverage.append([int(timeStamp),int(timeStamp)+time_duration])
                            sample +=1
                        l -= 1
                            


print("---------large--------------")

for i in range(len(BS_Data)):
    if BS_Data[i][1]== 'LargeCap':

        BS_time = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S.%f_%p") #%Y-%m-%d_%I-%M-%S.%f_%p
        for k in range(len(LargeCap_Data)):
            if (int(LargeCap_Data[k][4])==1 and int(LargeCap_Data[k][6]) ==1 ):
                sensorTime = datetime.strptime(LargeCap_Data[k][0],"%Y-%m-%d_%I-%M-%S_%p")
                if (BS_time >= (sensorTime+ timedelta(seconds = 10))):
                    l = k
                    sample=1
                    while (l > 0 and sample <= n_sample):
                        if (int(LargeCap_Data[l][3])==1 and int(LargeCap_Data[l][5]) ==1 ): #sample
                            timeStamp = float(LargeCap_Data[l][1])/1000
                            LargeCap_samples_coverage.append([int(timeStamp),int(timeStamp)+time_duration])
                            sample +=1
                        l -= 1
                            
       
print("---------slush--------------")
for i in range(len(BS_Data)):
    if BS_Data[i][1]== 'Stash':

        BS_time = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S.%f_%p") #%Y-%m-%d_%I-%M-%S.%f_%p
        for k in range(len(SlushCap_Data)):
            if (int(SlushCap_Data[k][4])==1 and int(SlushCap_Data[k][6]) ==1 ):
                sensorTime = datetime.strptime(SlushCap_Data[k][0],"%Y-%m-%d_%I-%M-%S_%p")
                if (BS_time >= (sensorTime+ timedelta(seconds = 10))):
                    l = k
                    sample =1
                    while (l > 0 and sample <= n_sample):
                        if (int(SlushCap_Data[l][3])==1 and int(SlushCap_Data[l][5]) ==1 ): #sample
                            timeStamp = float(SlushCap_Data[l][1])/1000
                            SlushCap_samples_coverage.append([int(timeStamp),int(timeStamp)+time_duration])
                            sample +=1
                        l -= 1
                            



print("---------Reconfig--------------")     
for i in range(len(BS_Data)):
    if BS_Data[i][1]== 'ReconfigCap':
        BS_time = datetime.strptime(BS_Data[i][0],"%Y-%m-%d_%I-%M-%S.%f_%p") #%Y-%m-%d_%I-%M-%S.%f_%p
        for k in range(len(ReconfigCap_Data)):
            if (int(ReconfigCap_Data[k][4])==1 and int(ReconfigCap_Data[k][6]) ==1 ):
                sensorTime = datetime.strptime(ReconfigCap_Data[k][0],"%Y-%m-%d_%I-%M-%S_%p")
                if (BS_time >= (sensorTime+ timedelta(seconds = 10))):
                    l = k
                    sample =1
                    while (l > 0 and sample <= n_sample):
                        if (int(ReconfigCap_Data[l][3])==1 and int(ReconfigCap_Data[l][5]) ==1 ): #sample
                            timeStamp = float(ReconfigCap_Data[l][1])/1000
                            ReconfigCap_samples_coverage.append([int(timeStamp),int(timeStamp)+time_duration])
                            sample +=1
                        l -=1
                            
    



print(SmallCap_samples_coverage)
#print("/////////////////////////")
#print(LargeCap_samples_coverage)
#print("/////////////////////////")
print(SlushCap_samples_coverage)
#print("/////////////////////////")
#print(ReconfigCap_samples_coverage)
#print("/////////////////////////")
ob = Solution()
print("----------------------------------------")
SmallCap_samples_coverage_merged_intervals = ob.solve(SmallCap_samples_coverage) #sort and merge intervals
print(SmallCap_samples_coverage_merged_intervals)
SmallCap_coverage_time =0
for i in range(len(SmallCap_samples_coverage_merged_intervals)):
    SmallCap_coverage_time += (SmallCap_samples_coverage_merged_intervals[i][1]-SmallCap_samples_coverage_merged_intervals[i][0])
print("SmallCap covered ")
print(SmallCap_coverage_time/900 *100)
print("seconds")


print("----------------------------------------")
LargeCap_samples_coverage_merged_intervals = ob.solve(LargeCap_samples_coverage) #sort and merge intervals
print(LargeCap_samples_coverage_merged_intervals)
LargeCap_coverage_time =0
for i in range(len(LargeCap_samples_coverage_merged_intervals)):
    LargeCap_coverage_time += (LargeCap_samples_coverage_merged_intervals[i][1]-LargeCap_samples_coverage_merged_intervals[i][0])
print("largeCap covered ")
print(LargeCap_coverage_time/900 *100)
print("seconds")

print("----------------------------------------")
SlushCap_samples_coverage_merged_intervals = ob.solve(SlushCap_samples_coverage) #sort and merge intervals
print(SlushCap_samples_coverage_merged_intervals)
SlushCap_coverage_time =0
for i in range(len(SlushCap_samples_coverage_merged_intervals)):
    SlushCap_coverage_time += (SlushCap_samples_coverage_merged_intervals[i][1]-SlushCap_samples_coverage_merged_intervals[i][0])
print("SlushCap covered ")
print(SlushCap_coverage_time/900 *100)
print("seconds")


print("----------------------------------------")
ReconfigCap_samples_coverage_merged_intervals = ob.solve(ReconfigCap_samples_coverage) #sort and merge intervals
print(ReconfigCap_samples_coverage_merged_intervals)
ReconfigCap_coverage_time =0
for i in range(len(ReconfigCap_samples_coverage_merged_intervals)):
    ReconfigCap_coverage_time += (ReconfigCap_samples_coverage_merged_intervals[i][1]-ReconfigCap_samples_coverage_merged_intervals[i][0])
print("ReconfigCap covered ")
print(ReconfigCap_coverage_time/900 *100)
print("seconds")
