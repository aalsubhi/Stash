CC=g++
CFLAGS=-g -Wall -pedantic -lm -Wno-deprecated
BREW=-I/usr/local/include -L/usr/local/lib
GSL=-I/usr/local/Cellar/gsl/1.16/include  -lgsl -lgslcblas

record: logData.cpp
	$(CC) logData.cpp $(CFLAGS) $(GSL) -o logData


clean:
	rm -rf logData logData.dSYM
