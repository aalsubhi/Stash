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


CSTD_FLAGS = -std=c++11 -funsigned-char
DEBUG_FLAGS = -g -g3 -ggdb -gdwarf-2
ERROR_FLAGS = -Wall -Wextra -Wshadow -Wfatal-errors
NO_ERROR_FLAGS = -Wno-unused-parameter -Wno-unknown-pragmas -Wno-unused-variable -Wno-type-limits -Wno-comment
MSP430_FLAGS = -mmcu=$(DEVICE) -mhwmult=f5series
REDUCE_SIZE_FLAGS = -O1

CXXFLAGS = -I $(SUPPORT_FILE_DIRECTORY) $(CSTD_FLAGS) $(DEBUG_FLAGS) $(ERROR_FLAGS) $(NO_ERROR_FLAGS) $(MSP430_FLAGS) $(REDUCE_SIZE_FLAGS)
LFLAGS = -L $(SUPPORT_FILE_DIRECTORY)


# mspdebug driver
DRIVER:= tilib

# Compiling
all: FIFOtest1.elf

%.elf : %.c
	$(G++) $(CXXFLAGS) $(LFLAGS) $< -o $@


# Upload to board
install: FIFOtest1.elf
	mspdebug $(DRIVER) "prog FIFOtest1.elf" --allow-fw-update


clean:
	rm -f  *.o *.elf

