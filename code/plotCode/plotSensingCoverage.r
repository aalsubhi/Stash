library(grid)
library(gridExtra)
library(ggplot2)
args <- commandArgs(trailingOnly=TRUE)

# read input

SenseingCoverage<- read.csv(file=args[1])

p1<- ggplot(SenseingCoverage, aes(Hardware,coverage_percentage, fill =Hardware)) +
geom_bar(stat = "identity", width = 0.5, position = position_dodge(width=0.9))+
geom_text(aes(label=paste0(coverage_percentage,"%"), vjust = -.5))+
scale_fill_manual(values=c("SmallUFoP+Stash"="darkolivegreen4","SmallUFoP"="deepskyblue2", "LargeUFoP"="coral1"))+ scale_x_discrete(labels=c("LargeUFoP","SmallUFoP","SmallUFoP\n+\nStash"))+
scale_y_continuous(expand = c(0, 0),n.breaks =10,limits=c(0,100))+
theme(legend.position = "none",
aspect.ratio = 1,
panel.border = element_blank(),
panel.grid = element_blank(),
panel.background = element_blank(),
axis.ticks.x= element_blank(),
axis.title.x = element_blank(),
plot.title =  element_blank(),
axis.line.y = element_line(color="black", size = 0.1),
axis.line.x = element_line(color="black", size = 0.1),
axis.text.x = element_text(size =9,face ="bold"),
plot.background = element_rect(
   fill = "NA",
   colour = "white",
   size = 0.2)

)+
ylab("Sensor Coverage (%)") #ggtitle("Sensing Coverage")+

output<-args[2]
outputname <-(file= paste(output ,".pdf", sep=""))
ggsave(filename = outputname,
       height = 3, width = 3, plot = p1, device='pdf'
      )
#p1
#dev.off()
