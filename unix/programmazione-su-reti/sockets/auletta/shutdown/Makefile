PROGS =  echocli echosrv
CFLAGS = -g 
CC = gcc
CLEANFILES = echocli echosrv echocli.o echosrv.o error.o str_echo.o str_cli.o writen.o readline.o my_read.o zombie.o

all: ${PROGS}

error.o: error.c
	${CC} ${CFLAGS} -c error.c

readline.o: readline.c
	${CC} ${CFLAGS} -c readline.c

my_read.o: my_read.c
	${CC} ${CFLAGS} -c my_read.c

writen.o: writen.c
	${CC} ${CFLAGS} -c writen.c

str_echo.o: str_echo.c
	${CC} ${CFLAGS} -c str_echo.c

str_cli.o: str_cli.c
	${CC} ${CFLAGS} -c str_cli.c

zombie.o: zombie.c
	${CC} ${CFLAGS} -c zombie.c

echocli:  echocli.o error.o readline.o my_read.o str_cli.o writen.o
	${CC} -o $@ $^

echosrv:  echosrv.o error.o readline.o my_read.o writen.o 
	${CC} -o $@ $^

clean:
	rm -f ${PROGS} ${CLEANFILES}

