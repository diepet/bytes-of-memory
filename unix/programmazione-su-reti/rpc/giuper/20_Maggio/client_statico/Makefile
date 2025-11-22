CC = gcc
CFLAGS = -g -DDEBUG
TITLE = "Programmazione su Reti -- G. Persiano giuper@dia.unisa.it"

PROG = server client
CLEANFILES = server.o client.o xdr_universal.o search.o

all: ${PROG}

server: server.o xdr_universal.o
	${CC} ${CFLAGS} -o $@ $^

client: client.o xdr_universal.o search.o
	${CC} ${CFLAGS} -o $@ $^

clean:
	rm -f ${PROG} ${CLEANFILES}

#per costruire gli html
html:
	mkdir -p HTML
	for i in *.[ch]; \
		do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done


