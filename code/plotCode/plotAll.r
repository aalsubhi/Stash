library(grid)
library(gridExtra)
library(ggplot2)
args <- commandArgs(trailingOnly=TRUE)

# read input

LargeCap_data <- read.csv(file=args[1])
SlushCap_data <- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[2], sep = ""))

SmallCap_data<- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[3], sep = ""))

adjustmentValue <- as.integer(args[4])
#path <- file.path(paste(normalizePath(dirname(args[1])),"/", sep = ""))


MaxTime <- max(max(LargeCap_data$endTime),max(SlushCap_data$endTime), max(SmallCap_data$endTime))
adjustaxis<- adjustmentValue - MaxTime
xMax<- MaxTime + adjustaxis
p1 <- ggplot(LargeCap_data , aes(color=Part))+geom_segment( aes(x= startTime, xend= endTime , y= Part, yend= Part ), size =4)+ scale_x_continuous(expand = c(0, 0),n.breaks =11, limits=c(0,xMax))+theme(legend.position = "none",
plot.margin = margin(1, 1, 0.1, 0.5, "cm"),
panel.grid = element_blank(),
axis.ticks.y= element_blank(),
#axis.title.y = element_blank(),
#axis.text.x = element_blank(),
axis.text.y = element_text(face = "bold", hjust = 0, size = 10),
axis.line.x = element_line(color="black", size = 0.5),
plot.title = element_text(size = 16,hjust = 0.45,vjust = 0.5),
panel.background = element_blank()) +ggtitle("Large Cap")+
scale_color_manual(values=c("MCU"="darkolivegreen4", "Radio"="coral1", "Sensor"="deepskyblue2"))+
xlab("Time in (s)")+scale_y_discrete(expand=c(0, 2.2))+ylab("Availability")


p2<- ggplot(SlushCap_data, aes(color=Part) )+geom_segment( aes(x = startTime, xend= endTime, y=Part, yend = Part ), size =4)+ scale_x_continuous(expand = c(0, 0),n.breaks =11,limits=c(0,xMax))+theme(legend.position = "none",
plot.margin = margin(1, 1, 0.1, 0.5, "cm"),
panel.grid = element_blank(),
axis.ticks.y = element_blank(),
plot.title = element_text(size = 16,hjust = 0.45, vjust = 0.5),
axis.line.x = element_line(color="black", size = 0.5),
axis.text.y = element_text(face = "bold", hjust = 0, size = 10),
panel.background = element_blank())+
ggtitle("Slush Cap")+
scale_color_manual(values=c("MCU"="darkolivegreen4", "Radio"="coral1", "Sensor"="deepskyblue2"))+
xlab("Time in (s)")+scale_y_discrete(expand=c(0,2.2))+ylab("Availability")


p3<- ggplot(SmallCap_data,aes(color= Part))+geom_segment( aes(x = startTime , xend= endTime, y= Part , yend= Part), size =4)+ scale_x_continuous(expand = c(0, 0),n.breaks =11,limits=c(0,xMax))+ theme(legend.position = "none",
plot.margin = margin(1,1, 0.1, 0.5, "cm"),  #c(bottom, left, top, right)
panel.grid = element_blank(),
axis.ticks.y= element_blank(),
#axis.title.y = element_blank(),
plot.title = element_text(size = 16,hjust = 0.45, vjust = 0.5),
axis.line.x = element_line(color="black", size = 0.5),
axis.text.y = element_text(face = "bold", hjust = 0, size = 10),
panel.background = element_blank())+
ggtitle("Small Cap") +xlab("Time in (s)")+scale_y_discrete(expand=c(0, 2.2))+
scale_color_manual(values=c("MCU"="darkolivegreen4", "Radio"="coral1", "Sensor"="deepskyblue2"))+ylab("Availability")



output<-args[5]
pdf(file= paste(output ,".pdf"))

#png(file=paste(path,basename(dirname(args[1])),".png"))

grid.arrange(p1, p2, p3, vp=viewport(width=1, height=1, clip = TRUE))
grid.rect(width = 1, height = 1, gp = gpar(lwd = 1, col = "black", fill = NA))

