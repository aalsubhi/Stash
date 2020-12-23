CC=clang++
#BREW=-I/usr/local/include -L/usr/local/lib
#GSL=-I/usr/local/Cellar/gsl/1.16/include  -lgsl -lgslcblas
COMMON=../../common
COMMONINCLUDES=-I$(COMMON)
CFLAGS=-g -Wall -pedantic -lm



emulate.out: emulate.cpp
		$(CC) $< $(CFLAGS) $(COMMONINCLUDES) -o $@


clean:
	rm -rf emulate.out emulate.dSYM
