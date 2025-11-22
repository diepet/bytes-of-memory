PROGS =  client server
CFLAGS = -g 
CC = gcc
CLEANFILES = client.o server.o client server error.o str_sum.o str_cli.o writen.o readline.o my_read.o zombie.o

all: ${PROGS}

error.o: error.c
	${CC} ${CFLAGS} -c error.c

readline.o: readline.c
	${CC} ${CFLAGS} -c readline.c

my_read.o: my_read.c
	${CC} ${CFLAGS} -c my_read.c

writen.o: writen.c
	${CC} ${CFLAGS} -c writen.c

str_sum.o: str_sum.c
	${CC} ${CFLAGS} -c str_sum.c

str_cli.o: str_cli.c
	${CC} ${CFLAGS} -c str_cli.c

zombie.o: zombie.c
	${CC} ${CFLAGS} -c zombie.c

client:  client.o error.o readline.o my_read.o str_cli.o writen.o
	${CC} -o $@ $^

server:  server.o error.o readline.o my_read.o str_sum.o writen.o zombie.o
	${CC} -o $@ $^

clean:
	rm -f ${PROGS} ${CLEANFILES}

