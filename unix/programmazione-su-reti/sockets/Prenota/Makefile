PROGS =  prenotacli prenotasrv
CFLAGS = -ggdb
CC = gcc
#CLEANFILES = echocli echosrv echocli.o echosrv.o error.o str_echo.o str_cli.o writen.o readline.o my_read.o zombie.o

all: ${PROGS}

error.o: error.c
	${CC} ${CFLAGS} -c error.c

readline.o: readline.c
	${CC} ${CFLAGS} -c readline.c

my_read.o: my_read.c
	${CC} ${CFLAGS} -c my_read.c

writen.o: writen.c
	${CC} ${CFLAGS} -c writen.c

readn.o: readn.c
	${CC} ${CFLAGS} -c readn.c

prenotacli:  client.c error.o readline.o my_read.o writen.o
	${CC} -o $@ $^

prenotasrv:  server.c error.o readline.o my_read.o writen.o
	${CC} ${CFLAGS} -o $@ $^

#clean:
#	rm -f ${PROGS} ${CLEANFILES}

