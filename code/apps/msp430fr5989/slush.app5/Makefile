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
G++      = $(MSPGCCDIR)/bin/msp430-elf-g++
GCC      = $(MSPGCCDIR)/bin/msp430-elf-gcc

#CXXFLAGS = -I . -I $(SUPPORT_FILE_DIRECTORY) -mmcu=$(DEVICE) -g -O0 -mhwmult=auto -std=c++17
RADIOPINS_INC_FILE = ../
CXXFLAGS = -I . -I $(SUPPORT_FILE_DIRECTORY)  -I  $(RADIOPINS_INC_FILE) -mmcu=$(DEVICE) -g  -mhwmult=auto
LFLAGS = -L . -L $(SUPPORT_FILE_DIRECTORY)
RADIOLIBDIR = ../../../radio_lib
# mspdebug driver
DRIVER:= tilib


all: cc1101.o Stash_App5.c reconfigStorageApp5.c Small_LargeCaps_App5.c
	$(GCC) $(CXXFLAGS) $(LFLAGS) $< Stash_App5.c -o Stash_App5.elf
	$(GCC) $(CXXFLAGS) $(LFLAGS) $< reconfigStorageApp5.c -o reconfigStorageApp5.elf
	$(GCC) $(CXXFLAGS) $(LFLAGS) $< Small_LargeCaps_App5.c -o Small_LargeCaps_App5.elf

cc1101.o :  $(RADIOLIBDIR)/cc1101.c
	$(GCC) -c $(CXXFLAGS) $(LFLAGS) $< -o $@

# Upload to board
 install_stash: Stash_App5.elf
	mspdebug $(DRIVER) "prog Stash_App5.elf" --allow-fw-update
	
install_reconfig: reconfigStorageApp5.elf
	mspdebug $(DRIVER) "prog reconfigStorageApp5.elf" --allow-fw-update

install_small_large: Small_LargeCaps_App5.elf
	mspdebug $(DRIVER) "prog Small_LargeCaps_App5.elf" --allow-fw-update



clean:
	rm -f  *.o *.elf
