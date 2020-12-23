library(grid)
#library(ggforce)
library(gridExtra)
library(ggplot2)
args <- commandArgs(trailingOnly=TRUE)

# read input

Sensors_data <- read.csv(file=args[1])
Sensors_start <- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[2], sep = ""))

Sensors_end<- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[3], sep = ""))
Sensors_mid1<- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[4], sep = ""))
Sensors_mid2<- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[5], sep = ""))

path <- file.path(paste(normalizePath(dirname(args[1])),"/", sep = ""))

 p1<-ggplot(Sensors_data , aes(color=Part))+geom_segment( aes(x= startTime, xend= endTime , y= Part, yend= Part ), size =4)+ scale_x_continuous(limits=c(0,max(Sensors_data$endTime)+5))+theme(legend.position = "none",
panel.grid = element_blank(),
axis.ticks.y= element_blank(),
axis.title.y = element_blank(),
plot.title = element_text(size = 12, face = "bold",margin = margin(b = -10,l =-20)),
axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
panel.background = element_blank()) +ggtitle("Sensor in all three configurations")+scale_y_discrete(expand=c(0,2.2))+xlab("Time in Seconds")
p2<- ggplot(Sensors_start, aes(color=Part) )+geom_segment( aes(x = startTime, xend= endTime, y=Part, yend = Part ), size =4)+ scale_x_continuous(limits=c(0,50))+theme(legend.position = "none",
    panel.grid = element_blank(),
    axis.ticks.y= element_blank(),
    axis.title.y = element_blank(),
    plot.title = element_blank(),
    axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
    panel.background = element_blank(),
    plot.background = element_rect(colour = "blue",size = 2))+ scale_y_discrete(expand=c(0,2.2))+ xlab("Time in Seconds")
p3<- ggplot(Sensors_end, aes(color=Part) )+geom_segment( aes(x = startTime, xend= endTime, y=Part, yend = Part ), size =4)+ scale_x_continuous(limits=c(570,700))+theme(legend.position = "none",
        panel.grid = element_blank(),
        axis.ticks.y= element_blank(),
        axis.title.y = element_blank(),
        plot.title = element_text(size = 12, face = "bold",margin = margin(b = -10,l =-20)),
        axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
        panel.background = element_blank(),
        plot.background = element_rect(colour = "red",size = 2))+ scale_y_discrete(expand=c(0,2.2))+ xlab("Time in Seconds")


p4<- ggplot(Sensors_mid1, aes(color=Part) )+geom_segment( aes(x = startTime, xend= endTime, y=Part, yend = Part ), size =4)+ scale_x_continuous(limits=c(70,307))+theme(legend.position = "none",
                        panel.grid = element_blank(),
                        axis.ticks.y= element_blank(),
                        axis.title.y = element_blank(),
                        plot.title = element_blank(),
                        axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
                        panel.background = element_blank(),
                        plot.background = element_rect(colour = "green",size = 3)
                        )+ scale_y_discrete(expand=c(0,2.2))+ xlab("Time in Seconds")


p5<- ggplot(Sensors_mid2, aes(color=Part) )+geom_segment( aes(x = startTime, xend= endTime, y=Part, yend = Part ), size =4)+ scale_x_continuous(limits=c(311,550))+theme(legend.position = "none",
                panel.grid = element_blank(),
                axis.ticks.y= element_blank(),
                axis.title.y = element_blank(),
                plot.title = element_blank(),
                axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
                panel.background = element_blank(),
                plot.background = element_rect(colour = "magenta",size = 3)
                )+ scale_y_discrete(expand=c(0,2.2))+ xlab("Time in Seconds")

#pdf(file=paste(path,"/",basename(dirname(args[1])),".pdf", sep = ""))

png(file=paste(path,basename(dirname(args[1])),".png"))


grid.arrange(p1,ncol=1)

 dev.off()
