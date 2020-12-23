library(grid)
library(gridExtra)
library(ggplot2)
args <- commandArgs(trailingOnly=TRUE)

# read input

LargeCap_data <- read.csv(file=args[1])
SlushCap_data <- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[2], sep = ""))

SmallCap_data<- read.csv(file= paste(normalizePath(dirname(args[1])),"/", args[3], sep = ""))
path <- file.path(paste(normalizePath(dirname(args[1])),"/", sep = ""))


p1 <- ggplot(LargeCap_data , aes(color=Part))+geom_segment( aes(x= startTime, xend= endTime , y= Part, yend= Part ), size =4)+ scale_x_continuous(limits=c(0,700))+theme(legend.position = "none",
panel.grid = element_blank(),
axis.ticks= element_blank(),
axis.title = element_blank(),
axis.text.x = element_blank(),
axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
plot.title = element_text(size = 12, face = "bold",margin = margin(b = -10, l =-20)),
panel.background = element_blank()) +ggtitle("220uF Main Cap")+scale_y_discrete(expand=c(0,2.2))
p2<- ggplot(SlushCap_data, aes(color=Part) )+geom_segment( aes(x = startTime, xend= endTime, y=Part, yend = Part ), size =4)+ scale_x_continuous(limits=c(0,700))+theme(legend.position = "none",
      panel.grid = element_blank(),
      axis.ticks= element_blank(),
      axis.title = element_blank(),
      axis.text.x = element_blank(),
      plot.title = element_text( size = 12, face = "bold", margin = margin(b = -10, l =-20)),
      axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
      panel.background = element_blank())+
     ggtitle("22uF Main Cap + Slush Cap")+ scale_y_discrete(expand=c(0,2.2)) 
p3<- ggplot(SmallCap_data,aes(color= Part))+geom_segment( aes(x = startTime , xend= endTime, y= Part , yend= Part), size =4)+ scale_x_continuous(limits=c(0,700))+ theme(legend.position = "none",
      panel.grid = element_blank(),
      axis.ticks.y= element_blank(),
      axis.title.y = element_blank(),
      plot.title = element_text(size = 12, face = "bold",margin = margin(b = -10,l =-20)),
      axis.text.y = element_text(face = "bold", hjust = 1, size = 12),
      panel.background = element_blank())+ggtitle("22uF Main Cap") +xlab("Time in (s)")+scale_y_discrete(expand=c(0, 2.2))

#pdf(file=paste(path,"/",basename(dirname(args[1])),".pdf", sep = ""))

png(file=paste(path,basename(dirname(args[1])),".png"))


grid.arrange(p1, p2, p3, ncol=1)

 dev.off()
