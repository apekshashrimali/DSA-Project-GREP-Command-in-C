grep: gfunction.o grep.o
	cc grep.o gfunction.o  -o grep
grep.o: grep.c grep.h
	cc -Wall -c grep.c
gfunction.o: gfunction.c grep.h 
	cc -Wall -c gfunction.c

