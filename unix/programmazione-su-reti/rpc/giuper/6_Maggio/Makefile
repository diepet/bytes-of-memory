CC = gcc
CFLAGS = -g
TITLE = "Programmazione su Reti -- G. Persiano giuper@dia.unisa.it"

PROG = server client
CLEANFILES = server.o xdr_filters.o client.o

all: ${PROG}

server: server.o xdr_filters.o
	${CC} ${CFLAGS} -o $@ $^

client: client.o xdr_filters.o
	${CC} ${CFLAGS} -o $@ $^

clean:
	rm -f ${PROG} ${CLEANFILES}

#per costruire gli html
html:
	for i in *.[ch]; \
		do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done
