
library(grid)
library(gridExtra)
library(ggplot2)


# read input

static2_traces_data <- read.csv("static2.csv")
mobile_traces_data <- read.csv("mobile.csv")
config_label_size <- 14
title_size <- 18


static_traces<-ggplot() +
geom_line(data = static2_traces_data, aes(x = Sequence, y = Volt), lwd=0.5, color = "dimgrey")+
geom_hline(yintercept=2.3, linetype=2,color = "red", size=2)+
geom_text(aes(1300, 2.3, label = "System\nOff"), color = "red", size = 5, fontface  = "bold")+
geom_hline(yintercept=2.9, linetype=2,color = "chartreuse4", size=2)+
geom_text(aes(1300, 2.9, label = "System\nON") , color = "chartreuse4", size = 5, fontface  = "bold")+
theme(legend.position = "none",
panel.grid = element_blank(),
plot.title = element_text(size = title_size,hjust = 0.45, vjust = -12),
axis.ticks= element_blank(),
axis.title= element_text(face = "bold",  size = config_label_size),
axis.text =  element_blank(),
axis.line = element_line(color="black", linewidth = 0.5, arrow = arrow(type='closed', length = unit(10,'pt'))),
,panel.background = element_blank()
)+ scale_y_continuous(expand = c(0, 0), limits=c(1.9,5.5))+scale_x_continuous(expand = c(-0.01, 0), limits=c(0,1400))+ ylab("Stored Energy")+xlab("Time")+ggtitle("Static Sensor")

mobile_traces <-  ggplot() + geom_line(data = mobile_traces_data, aes(x = Sequence, y = Volt), lwd=0.5, color = "dimgrey")+
geom_hline(yintercept=2.3, linetype=2,color = "red", size=2)+
geom_text(aes(1300, 2.3, label = "System\nOff"), color = "red", size = 5,fontface  = "bold")+
geom_hline(yintercept=2.9, linetype=2,color = "chartreuse4", size=2)+
geom_text(aes(1300, 2.9, label = "System\nON") , color = "chartreuse4", size = 5, fontface  = "bold")+
theme(legend.position = "none",
panel.grid = element_blank(),
plot.title = element_text(size = title_size,hjust = 0.45, vjust = -12),
axis.ticks= element_blank(),
axis.text =  element_blank(),
axis.title= element_text(face = "bold", size = config_label_size),
axis.line = element_line(color="black", linewidth = 0.5, arrow = arrow(type='closed', length = unit(10,'pt'))),
,panel.background = element_blank()
)+ scale_y_continuous(expand = c(0, 0), limits=c(1.9,5.5))+scale_x_continuous(expand = c(-0.01, 0), limits=c(0,1400))+ ylab("Stored Energy")+xlab("Time")+ggtitle("Mobile Sensor")


pdf(file= paste("indoor_solar_traces" ,".pdf",sep=""))

#png(file=paste(path,basename(dirname(args[1])),".png"))

#grid.arrange(p1, p3, p2, p4, vp=viewport(width=1, height=1, clip = TRUE))
grid.arrange( static_traces , mobile_traces,ncol = 1, vp=viewport(width=1, height=0.9, clip = TRUE))
