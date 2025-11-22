PROGS =  client server clientfork clientconn
CFLAGS = -g 
CC = gcc
CLEANFILES = client.o server.o clientconn.o error.o str_echo.o str_clinobl.o str_clifork.o writen.o readline.o my_read.o zombie.o connect_nobl.o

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

str_clinobl.o: str_clinobl.c
	${CC} ${CFLAGS} -c str_clinobl.c

str_clifork.o: str_clifork.c
	${CC} ${CFLAGS} -c str_clifork.c

zombie.o: zombie.c
	${CC} ${CFLAGS} -c zombie.c

connect_nobl.o: connect_nobl.c
	${CC} ${CFLAGS} -c connect_nobl.c

clientconn:  clientconn.o error.o readline.o my_read.o str_clinobl.o writen.o connect_nobl.o
	${CC} -o $@ $^

client:  client.o error.o readline.o my_read.o str_clinobl.o writen.o
	${CC} -o $@ $^

clientfork:  client.o error.o readline.o my_read.o str_clifork.o writen.o
	${CC} -o $@ $^

server:  server.o error.o readline.o my_read.o str_echo.o writen.o zombie.o
	${CC} -o $@ $^

clean:
	rm -f ${PROGS} ${CLEANFILES}

