#!/bin/bash -x

ifndef $(MSPGCCDIR)
	MSPGCCDIR=$(HOME)/ti/msp430-gcc
endif

#DEVICE = msp430fr5739
#DEVICE = msp430fr5969
#DEVICE = msp430fr6989
DEVICE = msp430fr5989
#paths
SUPPORT_FILE_DIRECTORY = $(MSPGCCDIR)/include

# compiler options
CC      = $(MSPGCCDIR)/bin/msp430-elf-g++
RADIOPINS_INC_FILE = ../
CXXFLAGS = -I . -I $(SUPPORT_FILE_DIRECTORY)  -I $(RADIOPINS_INC_FILE) -mmcu=$(DEVICE) -g -O0 -mhwmult=f5series -std=c++11
LFLAGS = -L . -L $(SUPPORT_FILE_DIRECTORY)
RADIOLIBDIR = ../../../radio_lib
# mspdebug driver
DRIVER:= tilib


all: cc1101.o slushApp3.c
	$(CC) $(CXXFLAGS) $(LFLAGS) $< slushApp3.c -o slushApp3.elf

cc1101.o :  $(RADIOLIBDIR)/cc1101.c
	$(CC) -c $(CXXFLAGS) $(LFLAGS) $< -o $@

# Upload to board
install: slushApp3.elf
	mspdebug $(DRIVER) "prog slushApp3.elf" --allow-fw-update


clean:
	rm -f  *.o *.elf
