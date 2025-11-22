CC = gcc
CFLAGS = -ggdb
CFLAGS = -ggdb -DDEBUG
TITLE = "Programmazione su Reti -- Esempio Lotto"

PROG = server client
CLEANFILES = server.o xdr_filters.o client.o

all: ${PROG}

lotto.o: lotto.c lotto.h
	${CC} ${CFLAGS} -c lotto.c

xdr_filters.o: xdr_filters.c lotto.h
	${CC} ${CFLAGS} -c xdr_filters.c

client.o: client.c lotto.h
	${CC} ${CFLAGS} -c client.c

server.o: server.c lotto.h
	${CC} ${CFLAGS} -c server.c

client: client.o xdr_filters.o lotto.o
	${CC} ${CFLAGS} -o $@ $^

server: server.o xdr_filters.o lotto.o
	${CC} ${CFLAGS} -o $@ $^

clean:
	rm -f ${PROG} ${CLEANFILES}

#per costruire gli html
html:
	for i in *.[ch]; \
		do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done
