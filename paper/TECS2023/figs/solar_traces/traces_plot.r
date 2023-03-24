
library(grid)
library(gridExtra)
library(ggplot2)
library(tinytex)
#tinytex::tlmgr_install('pdfcrop')

# read input

static2_traces_data <- read.csv("static2.csv")
mobile_traces_data <- read.csv("mobile.csv")
config_label_size <- 10
title_size <- 14

sample_s<- (max(static2_traces_data$Sequence)/600)
sample_rate <- 1/sample_s

for(i in 0:length(static2_traces_data$Sequence)) {

      static2_traces_data$Sequence[i] <- i * sample_rate
    
}


sample_s<- (max(mobile_traces_data$Sequence)/600)
sample_rate <- 1/sample_s

for(i in 0:length(mobile_traces_data$Sequence)) {

    mobile_traces_data$Sequence[i] <- i * sample_rate
    
}



for(i in 1:length(static2_traces_data$Volt)) {
  if(static2_traces_data$Volt[i] <= 2.8 )
  {
      if ((static2_traces_data$Volt[i] - 1 )>0)
      {
      static2_traces_data$Volt[i] <- static2_traces_data$Volt[i] - 1
      }
      
  }
}



static_traces<-ggplot() +
geom_line(data = static2_traces_data, aes(x = Sequence, y = Volt), lwd=0.1, color = "black")+
geom_hline(yintercept=2.3, linetype=2,color = "red", size=1)+
geom_text(aes(635, 2.6, label = "System Off"), color = "red", size = 3, fontface  = "bold")+
geom_hline(yintercept=2.9, linetype=2,color = "chartreuse4", size=1)+
geom_text(aes(635, 3.2, label = "System ON") , color = "chartreuse4", size = 3, fontface  = "bold")+
theme(legend.position = "none",
panel.grid = element_blank(),
plot.title = element_text(size = title_size,hjust = 0.45, vjust = -7),
#axis.ticks.y = element_blank(),
axis.title= element_text(face = "bold",  size = config_label_size),
#axis.text.y =  element_blank(),
axis.line = element_line(color="black", linewidth = 0.5, arrow = arrow(type='closed', length = unit(10,'pt'))),
,panel.background = element_blank()
)+ scale_y_continuous(expand = c(0, 0), limits=c(0.75,5.5), breaks = c(2.3,2.9))+scale_x_continuous(expand = c(-0.01, 0), limits=c(0,680), n.breaks =11)+ ylab("Harvested Voltage (V)")+xlab("Time (s)")+ggtitle("Static Indoor Harvesting")
#c(-0.01, 0)
mobile_traces <-  ggplot() + geom_line(data = mobile_traces_data, aes(x = Sequence, y = Volt), lwd=0.1, color = "black")+
geom_hline(yintercept=2.3, linetype=2,color = "red", size=1)+
geom_text(aes(635, 2.6, label = "System Off"), color = "red", size = 3,fontface  = "bold")+
geom_hline(yintercept=2.9, linetype=2,color = "chartreuse4", size=1)+
geom_text(aes(635, 3.2, label = "System ON") , color = "chartreuse4", size = 3, fontface  = "bold")+
theme(legend.position = "none",
panel.grid = element_blank(),
plot.title = element_text(size = title_size,hjust = 0.45, vjust = -1),
#axis.ticks.y = element_blank(),
#axis.text.y =  element_blank(),
axis.title= element_text(face = "bold", size = config_label_size),
axis.line = element_line(color="black", linewidth = 0.5, arrow = arrow(type='closed', length = unit(10,'pt'))),
,panel.background = element_blank()
)+ scale_y_continuous(expand = c(0, 0), limits=c(0.75,5.5), breaks = c(2.3,2.9))+scale_x_continuous(expand = c(-0.01, 0), limits=c(0,680), n.breaks =11)+ ylab("Harvested Voltage (V)")+xlab("Time (s)")+ggtitle("Dynamic Indoor Harvesting")




#png(file=paste(path,basename(dirname(args[1])),".png"))
pdf(file= paste("indoor_solar_traces" ,".pdf",sep=""))
#grid.arrange(p1, p3, p2, p4, vp=viewport(width=1, height=1, clip = TRUE))
grid.arrange( static_traces , mobile_traces,ncol = 1, vp=viewport(width=1, height=0.65, clip = TRUE))



 #after saving image, run pdfcrop to remove all white space from margins
system(command = "pdfcrop",
        args    = c("--margins \'0 0 0 0\'"  , "indoor_solar_traces.pdf",
                    "indoor_solar_traces.pdf")
       )
# pdfcrop --margins  '0 0 0 0'
