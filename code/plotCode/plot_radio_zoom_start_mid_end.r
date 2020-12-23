library(grid)
#library(ggforce)
library(gridExtra)
library(ggplot2)
args <- commandArgs(trailingOnly=TRUE)

# read input

Radios_data <- read.csv(file=args[1])
Radios_start <- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[2], sep = ""))

Radios_end<- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[3], sep = ""))

Radios_mid<- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[4], sep = ""))


path <- file.path(paste(normalizePath(dirname(args[1])),"/", sep = ""))

 p1<-ggplot(Radios_data  , aes(color=Part))+geom_segment( aes(x= startTime, xend= endTime , y= Part, yend= Part ), size =4)+ scale_x_continuous(limits=c(0,max(Radios_data$endTime)+5))+ geom_rect(data=Radios_data, mapping=aes(xmin=0, xmax=50, ymin=0.5, ymax=3.5), color="blue", fill=NA,alpha=0.5)+geom_rect(data=Radios_data, mapping=aes(xmin=570, xmax=max(Radios_data$endTime)+2, ymin=0.5, ymax=3.5), color="red",fill=NA, alpha=0.5)+ geom_rect(data=Radios_data, mapping=aes(xmin=100, xmax=500, ymin=0.5, ymax=3.5), color="green",fill=NA, alpha=0.5)+theme(legend.position = "none",
panel.grid = element_blank(),
axis.ticks.y= element_blank(),
axis.title.y = element_blank(),
plot.title = element_text(size = 12, face = "bold",margin = margin(b = -10,l =-20)),
axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
panel.background = element_blank()) +ggtitle("Radio in all three configurations")+scale_y_discrete(expand=c(0,2.2))+xlab("Time in Seconds")
p2<- ggplot(Radios_start , aes(color=Part) )+geom_segment( aes(x = startTime, xend= endTime, y=Part, yend = Part ), size =4)+ scale_x_continuous(limits=c(0,50))+theme(legend.position = "none",
    panel.grid = element_blank(),
    axis.ticks.y= element_blank(),
    axis.title.y = element_blank(),
    plot.title = element_text(size = 12, face = "bold",margin = margin(b = -10,l =-20)),
    axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
    panel.background = element_blank(),
    plot.background = element_rect(colour = "blue",size = 2))+ scale_y_discrete(expand=c(0,2.2))+ xlab("Time in Seconds")
p3<- ggplot(Radios_end , aes(color=Part) )+geom_segment( aes(x = startTime, xend= endTime, y=Part, yend = Part ), size =4)+ scale_x_continuous(limits=c(570,max(Radios_data$endTime)))+theme(legend.position = "none",
        panel.grid = element_blank(),
        axis.ticks.y= element_blank(),
        axis.title.y = element_blank(),
        plot.title = element_text(size = 12, face = "bold",margin = margin(b = -10,l =-20)),
        axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
        panel.background = element_blank(),
        plot.background = element_rect(colour = "red",size = 2))+ scale_y_discrete(expand=c(0,2.2))+ xlab("Time in Seconds")
p4<- ggplot(Radios_mid, aes(color=Part) )+geom_segment( aes(x = startTime, xend= endTime, y=Part, yend = Part ), size =4)+ scale_x_continuous(limits=c(100,500))+theme(legend.position = "none",
                                panel.grid = element_blank(),
                                axis.ticks.y= element_blank(),
                                axis.title.y = element_blank(),
                                plot.title = element_blank(),
                                axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
                                panel.background = element_blank(),
                                plot.background = element_rect(colour = "green",size = 3)
                                )+ scale_y_discrete(expand=c(0,2.2))+ xlab("Time in Seconds")

#pdf(file=paste(path,"/",basename(dirname(args[1])),".pdf", sep = ""))

png(file=paste(path,basename(dirname(args[1])),".png"))


grid.arrange(p1,grid.arrange(p2,p3,ncol=2),p4,ncol=1)

 dev.off()
