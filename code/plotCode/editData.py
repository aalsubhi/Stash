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
path = os.path.dirname(argumentList[0])
inputfile2 =  argumentList[1]
inputfile3 = argumentList[2]



###############################################################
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
################################################################




LargeCapFinalData =[]
SlushCapFinalData =[]
SmallCapFinalData =[]

for i in range(len(LargeCapData)):
    LargeCapFinalData.append([LargeCapData[i][2],LargeCapData[i][3]])
   
for i in range(len(SlushCapData)):
    SlushCapFinalData.append([SlushCapData[i][2],SlushCapData[i][3]])


for i in range(len(SmallCapData)):
    SmallCapFinalData.append([SmallCapData[i][2],SmallCapData[i][3]])
###############################################################
outputfile1 = inputfile1.strip(".txt")+"Edited.csv"
outputfile2 = inputfile2.strip(".txt")+"Edited.csv"
outputfile3 = inputfile3.strip(".txt")+"Edited.csv"

with open(outputfile1, 'w') as writeFile1:
	writer = csv.writer(writeFile1)
	writer.writerows(LargeCapFinalData)

writeFile1.close()

with open(outputfile2, 'w') as writeFile2:
	writer = csv.writer(writeFile2)
	writer.writerows(SlushCapFinalData)

writeFile2.close()

with open(outputfile3, 'w') as writeFile3:
	writer = csv.writer(writeFile3)
	writer.writerows(SmallCapFinalData)

writeFile3.close()

####################################################################

for i in range(len(LargeCapFinalData)):
    milliseconds = (int(LargeCapFinalData[i][0]) / 1000) % 1000
    seconds = (((int(LargeCapFinalData[i][0]) / 1000) - milliseconds)/1000)%60
    minutes = (((((int(LargeCapFinalData[i][0])/ 1000) - milliseconds)/1000) - seconds)/60) %60
    timeStamp =str(minutes)+":"+str(seconds)+":"+str(milliseconds)
    LargeCapFinalData[i][0] = timeStamp

for i in range(len(SlushCapFinalData)):
    milliseconds = (int(SlushCapFinalData[i][0]) / 1000) % 1000
    seconds = (((int(SlushCapFinalData[i][0]) / 1000) - milliseconds)/1000)%60
    minutes = (((((int(SlushCapFinalData[i][0])/ 1000) - milliseconds)/1000) - seconds)/60) %60
    timeStamp =str(minutes)+":"+str(seconds)+":"+str(milliseconds)
    SlushCapFinalData[i][0] = timeStamp


for i in range(len(SmallCapFinalData)):
    milliseconds = (int(SmallCapFinalData[i][0]) / 1000) % 1000
    seconds = (((int(SmallCapFinalData[i][0]) / 1000) - milliseconds)/1000)%60
    minutes = (((((int(SmallCapFinalData[i][0])/ 1000) - milliseconds)/1000) - seconds)/60) %60
    timeStamp =str(minutes)+":"+str(seconds)+":"+str(milliseconds)
    SmallCapFinalData[i][0] = timeStamp


#########################################################################
outputfile1 = inputfile1.strip(".txt")+"Formated_Time.csv"
outputfile2 = inputfile2.strip(".txt")+"Formated_Time.csv"
outputfile3 = inputfile3.strip(".txt")+"Formated_Time.csv"

with open(outputfile1, 'w') as writeFile1:
	writer = csv.writer(writeFile1)
	writer.writerows(LargeCapFinalData)

writeFile1.close()

with open(outputfile2, 'w') as writeFile2:
	writer = csv.writer(writeFile2)
	writer.writerows(SlushCapFinalData)

writeFile2.close()

with open(outputfile3, 'w') as writeFile3:
	writer = csv.writer(writeFile3)
	writer.writerows(SmallCapFinalData)

writeFile3.close()
