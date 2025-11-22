PROGS =  client server 
CFLAGS = -g
CC = gcc
CLEANFILES = client.o server.o dg_cli.o dg_echo.o error.o 

all: ${PROGS}

error.o: error.c
	${CC} ${CFLAGS} -c error.c

dg_echo.o: dg_echo.c
	${CC} ${CFLAGS} -c dg_echo.c

dg_cli.o: dg_cli.c
	${CC} ${CFLAGS} -c dg_cli.c

client:  client.o dg_cli.o error.o
	${CC} -o $@ $^

server:  server.o dg_echo.o error.o
	${CC} -o $@ $^

clean:
	rm -f ${PROGS} ${CLEANFILES}

