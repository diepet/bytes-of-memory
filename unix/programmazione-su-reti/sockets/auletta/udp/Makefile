PROGS =  udpclient udpserver udpclientconnect countclient countserver servselect
CFLAGS = -g
CC = gcc
CLEANFILES = udpclientconnect.o udpclient.o udpserver.o servselect.o countcli.o countsrv.o dg_cli.o dg_echo.o error.o dg_count.o dg_loop.o str_echo.o readline.o my_read.o writen.o

all: ${PROGS}

error.o: error.c
	${CC} ${CFLAGS} -c error.c

zombie.o: zombie.c
	${CC} ${CFLAGS} -c zombie.c

str_echo.o: str_echo.c
	${CC} ${CFLAGS} -c str_echo.c

writen.o: writen.c
	${CC} ${CFLAGS} -c writen.c

readline.o: readline.c
	${CC} ${CFLAGS} -c readline.c

my_read.o: my_read.c
	${CC} ${CFLAGS} -c my_read.c

dg_echo.o: dg_echo.c
	${CC} ${CFLAGS} -c dg_echo.c

dg_cli.o: dg_cli.c
	${CC} ${CFLAGS} -c dg_cli.c

dg_count.o: dg_count.c
	${CC} ${CFLAGS} -c dg_count.c

dg_loop.o: dg_loop.c
	${CC} ${CFLAGS} -c dg_loop.c

udpclient:  udpclient.o dg_cli.o error.o
	${CC} -o $@ $^

udpclientconnect:  udpclient.o dg_cliconnect.o error.o
	${CC} -o $@ $^

udpserver:  udpserver.o dg_echo.o error.o
	${CC} -o $@ $^

servselect:  servselect.o dg_echo.o error.o zombie.o str_echo.o readline.o my_read.o writen.o
	${CC} -o $@ $^

countclient:  countcli.o dg_loop.o error.o
	${CC} -o $@ $^

countserver:  countsrv.o dg_count.o error.o
	${CC} -o $@ $^

clean:
	rm -f ${PROGS} ${CLEANFILES}

