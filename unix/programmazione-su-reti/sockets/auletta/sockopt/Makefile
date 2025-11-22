PROGS =	checkopts sockopts rcvbufset
CFLAGS = -g
CC = gcc
CLEANFILES = checkopts sockopts rcvbufset error.o checkopts.o sockopts.o rcvbufset.o

all:	${PROGS}

error.o:	error.c
		${CC} ${CFLAGS} -c error.c

sockopts:	sockopts.o error.o 
		${CC} ${CFLAGS} -o $@ $^

rcvbufset:	rcvbufset.o error.o 
		${CC} ${CFLAGS} -o $@ $^

checkopts:	checkopts.o error.o 
		${CC} ${CFLAGS} -o $@ $^

clean:
		rm -f ${PROGS} ${CLEANFILES}
