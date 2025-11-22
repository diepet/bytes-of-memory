CC = gcc
CFLAGS = -ggdb
CFLAGS = -ggdb -DDEBUG
TITLE = "Programmazione su Reti -- Banca"

PROG = server client
CLEANFILES = server.o client.o banca.o list.o

all: ${PROG}

banca.o: banca.c banca.h
	${CC} ${CFLAGS} -c banca.c

list.o: list.c list.h
	${CC} ${CFLAGS} -c list.c

client.o: client.c banca.h
	${CC} ${CFLAGS} -c client.c

server.o: server.c banca.h
	${CC} ${CFLAGS} -c server.c

client: client.o banca.o list.o
	${CC} ${CFLAGS} -o $@ $^

server: server.o banca.o list.o
	${CC} ${CFLAGS} -o $@ $^

clean:
	rm -f ${PROG} ${CLEANFILES}

#per costruire gli html
html:
	for i in *.[ch]; \
		do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done


