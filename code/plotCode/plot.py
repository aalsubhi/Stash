import matplotlib.pyplot as plt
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
#path = os.path.dirname(argumentList[0])
#inputfile2 =  path+'/'+argumentList[1]
#inputfile3 = path+'/'+argumentList[2]
inputfile2 =  argumentList[1]
inputfile3 = argumentList[2]
#outputfile = inputfile1.strip(".txt")+"Edited.csv"
with open(inputfile1) as _file1:
    csv_reader= csv.reader(_file1, delimiter=',')
    LargeCapData = list(csv_reader)

_file1.close()
        
with open(inputfile2) as _file2:
    csv_reader= csv.reader(_file2, delimiter=',')
    SlushCapData = list(csv_reader)

_file2.close()



with open(inputfile3) as _file3:
    csv_reader= csv.reader(_file3, delimiter=',')
    SmallCapData = list(csv_reader)

_file3.close()       





LargeCapX=[]
LargeCapY=[]
for i in range(len(LargeCapData)):
    LargeCapX.append(LargeCapData[i][0])
    LargeCapY.append(LargeCapData[i][1])

SlushCapX=[]
SlushCapY=[]
for i in range(len(SlushCapData)):
    SlushCapX.append(SlushCapData[i][0])
    SlushCapY.append(SlushCapData[i][1])

SmallCapX=[]
SmallCapY=[]
for i in range(len(SmallCapData)):
    SmallCapX.append(SmallCapData[i][0])
    SmallCapY.append(SmallCapData[i][1])


fig =plt.figure() # create a plot figure
fig.subplots_adjust(hspace=.5)
# create the first of two panels and set current axis
ax1=plt.subplot(3,1,1,) # (rows, columns, panel number)
plt.step(LargeCapX,LargeCapY)
plt.setp(ax1.get_xticklabels(), visible=False)
#plt.ylabel('MCU')
#plt.xlabel('Time')
plt.title('Main Large Cap 220uF')
# create the second panel and set current axis
ax2 = plt.subplot(3, 1, 2)
plt.step(SlushCapX,SlushCapY)
plt.setp(ax2.get_xticklabels(), visible=False)
#plt.ylabel('MCU')
#plt.xlabel('Time')
plt.title('Slush Cap')
#plt.xticks(rotation=90)
# create the third panel and set current axis
ax3= plt.subplot(3, 1, 3)
plt.step(SmallCapX,SmallCapY)
#plt.ylabel('MCU')
#plt.xlabel('Time')
plt.title('Main Small Cap 22uF')
plt.xticks(rotation=90,fontsize=6)
plt.tight_layout()
plt.show()
