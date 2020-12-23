import csv
import getopt, sys, os
#import matplotlib.pyplot as plt
inputfile1=' '

# read commandline arguments, first
fullCmdArguments = sys.argv
# - further arguments
argumentList = fullCmdArguments[1:]
inputfile1 = argumentList[0]

with open(inputfile1) as _file1:
    csv_reader= csv.reader(_file1, delimiter=',')
    _Data = list(csv_reader)

_file1.close()


####################################################################


for i in range(len(_Data)):
        if int(_Data[i][3])== 1:
                temp = ((int(_Data[i+1][2])- int(_Data[i][2])))* 0.001
                print ("ON",temp)
                if temp >150.0:
                        print("Start time When turns ON: ", (int(_Data[i][2])* 0.001))
                        print("End time When turns OFF:",(int(_Data[i+1][2])* 0.001) )
        elif int(_Data[i][3])== 0 and i <len(_Data)-2:
                 temp = ((int(_Data[i+1][2])- int(_Data[i][2])))* 0.001
                 print ("OFF",temp)
                
