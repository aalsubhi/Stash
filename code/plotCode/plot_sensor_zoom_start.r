library(grid)
#library(ggforce)
library(gridExtra)
library(ggplot2)
args <- commandArgs(trailingOnly=TRUE)

# read input

Sensors_data <- read.csv(file=args[1])

path <- file.path(paste(normalizePath(dirname(args[1])),"/", sep = ""))

 p1<-ggplot(Sensors_data , aes(color=Part))+geom_segment( aes(x= startTime, xend= endTime , y= Part, yend= Part ), size =4)+ scale_x_continuous(limits=c(0,700))+theme(legend.position = "none",
panel.grid = element_blank(),
axis.ticks.y= element_blank(),
axis.title.y = element_blank(),
plot.title = element_text(size = 12, face = "bold",margin = margin(b = -10,l =-20)),
axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
panel.background = element_blank()) +ggtitle("Sensors in all three configurations")+scale_y_discrete(expand=c(0,2.2))+xlab("Time in Seconds")
p2<- ggplot(Sensors_data, aes(color=Part) )+geom_segment( aes(x = startTime, xend= 50, y=Part, yend = Part ), size =4)+ scale_x_continuous(limits=c(0,50))+theme(legend.position = "none",
    panel.grid = element_blank(),
    axis.ticks.y= element_blank(),
    axis.title.y = element_blank(),
    plot.title = element_text(size = 12, face = "bold",margin = margin(b = -10,l =-20)),
    axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
    panel.background = element_blank())+ scale_y_discrete(expand=c(0,2.2))+ xlab("Time in Seconds")

#pdf(file=paste(path,"/",basename(dirname(args[1])),".pdf", sep = ""))

png(file=paste(path,basename(dirname(args[1])),".png"))


grid.arrange(p1,p2, ncol=1)

 dev.off()
