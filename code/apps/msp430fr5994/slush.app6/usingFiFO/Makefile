#!/bin/bash -x

ifndef $(MSPGCCDIR)
	MSPGCCDIR=$(HOME)/ti/msp430-gcc
endif

#DEVICE = msp430fr5739
#DEVICE = msp430fr5969
#DEVICE = msp430fr6989
#DEVICE = msp430fr5989
DEVICE = msp430fr5994
#paths
SUPPORT_FILE_DIRECTORY = $(MSPGCCDIR)/include

# compiler options
G++      = $(MSPGCCDIR)/bin/msp430-elf-g++
GCC      = $(MSPGCCDIR)/bin/msp430-elf-gcc
RADIOPINS_INC_FILE = ../../
CXXFLAGS = -I . -I $(SUPPORT_FILE_DIRECTORY) -I $(RADIOPINS_INC_FILE) -mmcu=$(DEVICE) -g -O0 -mhwmult=f5series  -std=c++11
#CXXFLAGS = -I . -I $(SUPPORT_FILE_DIRECTORY)  -I $(RADIOPINS_INC_FILE) -mmcu=$(DEVICE) -g  -mhwmult=auto
LFLAGS = -L . -L $(SUPPORT_FILE_DIRECTORY)
RADIOLIBDIR = ../../../../radio_lib
# mspdebug driver
DRIVER:= tilib


all: cc1101.o slushApp6.c
	$(G++) $(CXXFLAGS) $(LFLAGS) $< slushApp6.c -o slushApp6.elf

cc1101.o :  $(RADIOLIBDIR)/cc1101.c
	$(G++) -c $(CXXFLAGS) $(LFLAGS) $< -o $@

# Upload to board
install: slushApp6.elf
	mspdebug $(DRIVER) "prog slushApp6.elf" --allow-fw-update


clean:
	rm -f  *.o *.elf
