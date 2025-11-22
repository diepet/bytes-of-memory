PROGS =	hostent daytimecli daytimesrv
CFLAGS = -g
CLEANFILES = hostent daytimecli daytimesrv hostent.o daytimecli.o daytimesrv.o

all:	${PROGS}

error.o:	error.c
		${CC} ${CFLAGS} -c error.c 
		
hostent:	hostent.o error.o
		${CC} -o $@ $^

daytimecli:	daytimecli.o error.o
		${CC} -o $@ $^

daytimesrv:	daytimesrv.o error.o
		${CC} -o $@ $^

clean:
		rm -f ${PROGS} ${CLEANFILES}
