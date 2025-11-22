PROGS =  echocli echosrv echosrvsig
CFLAGS = -g
CC = gcc
CLEANFILES = echocli.o echosrv.o error.o str_echo.o str_cli.o writen.o readline.o my_read.o echosrvsig.o zombie.o

all: ${PROGS}

daytimetcpcli.o: daytimetcpcli.c
	${CC} ${CFLAGS} -c daytimetcpcli.c

daytimetcpsrv.o: daytimetcpsrv.c
	${CC} ${CFLAGS} -c daytimetcpsrv.c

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

echosrv:  echosrv.o error.o readline.o my_read.o str_echo.o writen.o
	${CC} -o $@ $^

echosrvsig:  echosrvsig.o zombie.o error.o readline.o my_read.o str_echo.o writen.o
	${CC} -o $@ $^

clean:
	rm -f ${PROGS} ${CLEANFILES}

