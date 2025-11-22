PROGS =  client server 
CFLAGS = -g
CC = gcc
CLEANFILES = client.o server.o dg_incr.o error.o

all: ${PROGS}

error.o: error.c
	${CC} ${CFLAGS} -c error.c

dg_incr.o: dg_incr.c
	${CC} ${CFLAGS} -c dg_incr.c

dg_cli.o: dg_cli.c
	${CC} ${CFLAGS} -c dg_cli.c

client:  client.o dg_cli.o error.o
	${CC} -o $@ $^

server:  server.o dg_incr.o error.o
	${CC} -o $@ $^

clean:
	rm -f ${PROGS} ${CLEANFILES}

