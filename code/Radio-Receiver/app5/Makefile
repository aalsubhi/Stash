ifndef $(MSPGCCDIR)
	MSPGCCDIR=$(HOME)/ti/msp430-gcc
endif
SUPPORT_FILE_DIRECTORY =$(MSPGCCDIR)/include

DDEVICE_ID = 1

DEVICE  = msp430fr5994
CC      = $(MSPGCCDIR)/bin/msp430-elf-g++
GDB     = $(MSPGCCDIR)/bin/msp430-elf-gdb
PINS_INC_FILE = ../
CSTD_FLAGS = -std=c++11 -funsigned-char
DEBUG_FLAGS = -g -g3 -ggdb -gdwarf-2
ERROR_FLAGS = -Wall -Wextra -Wshadow -Wfatal-errors
NO_ERROR_FLAGS = -Wno-unused-parameter -Wno-unknown-pragmas -Wno-unused-variable -Wno-type-limits -Wno-comment
MSP430_FLAGS = -mmcu=$(DEVICE) -mhwmult=f5series
REDUCE_SIZE_FLAGS = -O0

CXXFLAGS = -I $(SUPPORT_FILE_DIRECTORY) -I $(PINS_INC_FILE) $(CSTD_FLAGS) $(DEBUG_FLAGS) $(ERROR_FLAGS) $(NO_ERROR_FLAGS) $(MSP430_FLAGS) $(REDUCE_SIZE_FLAGS)
LFLAGS = -L $(SUPPORT_FILE_DIRECTORY)

RADIOLIBDIR = ../../radio_lib
UARTDIR = ../UART

OBJ = cc1101.o serialmonitor.o

all: $(OBJ) app5.rx.c
	$(CC) $(CXXFLAGS) -DDEVICE_ID=$(DDEVICE_ID) $(LFLAGS) $^ -o app5.rx.elf

cc1101.o : $(RADIOLIBDIR)/cc1101.c
	$(CC) -c $(CXXFLAGS) $(LFLAGS) $< -o $@

serialmonitor.o : $(UARTDIR)/serialmonitor.c
	$(CC) -c $(CXXFLAGS) $(LFLAGS) $< -o $@


install: all
	mspdebug tilib "prog app5.rx.elf" --allow-fw-update

debug: all
	gdb_agent_console /opt/ti/gcc/msp430.dat

gdb:
	$(GDB) rx.elf

clean:
	rm -f *.elf *.asm *.o
