PROGS =  daytimetcpcli daytimetcpsrv
CFLAGS = -g
CC = gcc
CLEANFILES = daytimetcpcli.o daytimetcpsrv.o error.o

all: ${PROGS}

# prime due regole superflue

daytimetcpcli.o: daytimetcpcli.c
	${CC} ${CFLAGS} -c daytimetcpcli.c

daytimetcpsrv.o: daytimetcpsrv.c
	${CC} ${CFLAGS} -c daytimetcpsrv.c

error.o: error.c
	${CC} ${CFLAGS} -c error.c

daytimetcpcli:  daytimetcpcli.o error.o
	${CC} -o $@ $^

daytimetcpsrv:  daytimetcpsrv.o error.o
	${CC} -o $@ $^

clean:
	rm -f ${PROGS} ${CLEANFILES}

