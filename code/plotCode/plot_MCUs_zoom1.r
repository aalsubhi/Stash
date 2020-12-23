library(grid)
library(ggforce)
library(gridExtra)
library(ggplot2)
args <- commandArgs(trailingOnly=TRUE)

# read input

MCUs_data <- read.csv(file=args[1])

path <- file.path(paste(normalizePath(dirname(args[1])),"/", sep = ""))

 p1<-ggplot(MCUs_data , aes(color=Part))+geom_segment( aes(x= startTime, xend= endTime , y= Part, yend= Part ), size =4)+ scale_x_continuous(limits=c(0,700))+theme(legend.position = "none",
panel.grid = element_blank(),
axis.ticks.y= element_blank(),
axis.title.y = element_blank(),
plot.title = element_text(size = 12, face = "bold",margin = margin(b = -10,l =-20)),
axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
panel.background = element_blank()) +ggtitle("MCU in all three configurations")+scale_y_discrete(expand=c(0,2.2))+facet_zoom(x = xlim(0,50)) 


#pdf(file=paste(path,"/",basename(dirname(args[1])),".pdf", sep = ""))

png(file=paste(path,basename(dirname(args[1])),".png"))

p1
#grid.arrange(p1,grid.arrange(p2, p3, ncol=2), ncol=1)

 dev.off()
