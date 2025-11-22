CC = gcc
CFLAGS = -ggdb
CFLAGS = -ggdb -DDEBUG
TITLE = "Programmazione su Reti -- Banca"

PROG = server client
CLEANFILES = server.o client.o vect_int.o

all: ${PROG}

vect_int.o: vect_int.c vect_int.h
	${CC} ${CFLAGS} -c vect_int.c

client.o: client.c vect_int.h
	${CC} ${CFLAGS} -c client.c

server.o: server.c vect_int.h
	${CC} ${CFLAGS} -c server.c

client: client.o vect_int.o
	${CC} ${CFLAGS} -o $@ $^

server: server.o vect_int.o
	${CC} ${CFLAGS} -o $@ $^

clean:
	rm -f ${PROG} ${CLEANFILES}

#per costruire gli html
html:
	for i in *.[ch]; \
		do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done


