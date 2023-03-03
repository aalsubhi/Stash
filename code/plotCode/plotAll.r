library(grid)
library(gridExtra)
library(ggplot2)

args <- commandArgs(trailingOnly=TRUE)

# read input

LargeCap_data <- read.csv(file=args[1])
SlushCap_data <- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[2], sep = ""))

SmallCap_data<- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[3], sep = ""))
ReconfigCap_data<- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[4], sep = ""))

adjustmentValue <- as.integer(args[5])
#path <- file.path(paste(normalizePath(dirname(args[1])),"/", sep = ""))
config_label_size <- 14
title_size <- 18

MaxTime <- max(max(LargeCap_data$endTime),max(SlushCap_data$endTime), max(SmallCap_data$endTime))
adjustaxis<- adjustmentValue - MaxTime
xMax<- MaxTime + adjustaxis


large <- ggplot(LargeCap_data , aes(color=Part))+geom_segment( aes(x= startTime, xend= endTime , y= Part, yend= Part ), linewidth =6)+ scale_x_continuous(expand = c(0, 0),n.breaks =11, limits=c(0,xMax))+theme(legend.position = "none",
plot.margin = unit(c(-2,1,1,0.5),"cm"), #c(bottom,left,top,right)
panel.grid = element_blank(),
axis.ticks.y= element_blank(),
#axis.title.x = element_blank(),
axis.title.y = element_text(hjust= 0.1),
axis.text.y = element_text(face = "bold", hjust = 0, size = config_label_size),
axis.line.x = element_line(color="black", linewidth = 0.5),
plot.title = element_text(size = title_size,hjust = 0.45,vjust = -12)
,panel.background = element_blank()
) +ggtitle("Large_FE")+
scale_color_manual(values=c("MCU"="darkolivegreen4","Sensor"="deepskyblue2","Radio"="coral1"))+
scale_y_discrete(limits = c("MCU", "Sensor", "Radio"),expand = expansion(mult = c(0.2, 2)), drop=FALSE)+ylab("Availability")+xlab("Time in (s)")


stash<- ggplot(SlushCap_data, aes(color=Part) )+geom_segment( aes(x = startTime, xend= endTime, y=Part, yend = Part ), linewidth =6)+ scale_x_continuous(expand = c(0, 0),n.breaks =11,limits=c(0,xMax))+theme(legend.position = "none",
plot.margin = margin(-2, 1, 1, 0.5, "cm"),  #top, right, bottom, left
panel.grid = element_blank(),
#axis.title.x = element_blank(),
axis.title.y = element_text(hjust= 0.1),
axis.ticks.y = element_blank(),
plot.title = element_text(size = title_size,hjust = 0.45, vjust = -12),
axis.line.x = element_line(color="black", linewidth = 0.5),
axis.text.y = element_text(face = "bold", hjust = 0, size = config_label_size),
panel.background = element_blank()
)+
ggtitle("Small_FE+Stash")+
scale_color_manual(values=c("MCU"="darkolivegreen4", "Sensor"="deepskyblue2", "Radio"="coral1"))+
scale_y_discrete(limits = c("MCU", "Sensor", "Radio"),expand = expansion(mult = c(0.2, 2) ),drop=FALSE)+ylab("Availability")+xlab("Time in (s)")


reconfig<- ggplot(ReconfigCap_data, aes(color=Part) )+geom_segment( aes(x = startTime, xend= endTime, y=Part, yend = Part ), linewidth =6)+ scale_x_continuous(expand = c(0, 0),n.breaks =11,limits=c(0,xMax))+theme(legend.position = "none",
plot.margin = margin(-2, 1, 1, 0.5, "cm"),  #top, right, bottom, left
panel.grid = element_blank(),
#axis.title.x = element_blank(),
axis.title.y = element_text(hjust= 0.1),
axis.ticks.y = element_blank(),
plot.title = element_text(size = title_size,hjust = 0.45, vjust = -12),
axis.line.x = element_line(color="black", linewidth = 0.5),
axis.text.y = element_text(face = "bold", hjust = 0, size = config_label_size),
panel.background = element_blank()
)+
ggtitle("Reconfig_FE")+
scale_color_manual(values=c("MCU"="darkolivegreen4", "Sensor"="deepskyblue2", "Radio"="coral1"))+
scale_y_discrete(limits = c("MCU", "Sensor", "Radio"),expand = expansion(mult = c(0.2, 2) ),drop=FALSE)+ylab("Availability")+xlab("Time in (s)")



small<- ggplot(SmallCap_data,aes(color= Part))+geom_segment( aes(x = startTime , xend= endTime, y= Part , yend= Part), linewidth =6)+ scale_x_continuous(expand = c(0, 0),n.breaks =11,limits=c(0,xMax),position = "bottom")+ theme(legend.position = "none",
plot.margin = margin(-2,1, 1, 0.5, "cm"),  #c(bottom, left, top, right)
panel.grid = element_blank(),
axis.ticks.y= element_blank(),
axis.title.y = element_text(hjust= 0.1),
plot.title = element_text(size = title_size,hjust = 0.45, vjust = -12),
axis.line.x = element_line(color="black", linewidth = 0.5),
axis.text.y = element_text(face = "bold", hjust = 0, size = config_label_size),
panel.border = element_blank(),
panel.background = element_blank()
)+
ggtitle("Small_FE") +xlab("Time in (s)")+scale_y_discrete(limits = c("MCU", "Sensor", "Radio"),expand = expansion(mult = c(0.2,2)),drop=FALSE)+
scale_color_manual(values=c("MCU"="darkolivegreen4",  "Sensor"="deepskyblue2", "Radio"="coral1"))+ylab("Availability")



output<-args[6]
pdf(file= paste(output ,".pdf",sep=""))

#png(file=paste(path,basename(dirname(args[1])),".png"))

#grid.arrange(p1, p3, p2, p4, vp=viewport(width=1, height=1, clip = TRUE))
grid.arrange( large , reconfig, small, stash, ncol = 1, vp=viewport(width=1, height=0.9, clip = TRUE))

#grid.rect(width = 1, height = 1, gp = gpar(lwd = 1, col = "black", fill = NA))

