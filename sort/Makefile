
CC = gcc
# CFLAGS = -Wall
CFLAGS += -ggdb -std=gnu23 -Wall

sort: sort.c getargs.o strextra.o libextra.o
	$(CC) -o sort sort.c getargs.o strextra.o libextra.o

getargs.o: getargs.c getargs.h
	$(CC) $(CFLAGS) -c -o getargs.o getargs.c

strextra.o: strextra.c strextra.h
	$(CC) $(CFLAGS) -c -o strextra.o strextra.c

libextra.o: libextra.c libextra.h
	$(CC) $(CFLAGS) -c -o libextra.o libextra.c

clean:
	rm sort *.o
