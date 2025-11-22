CC = gcc
CFLAGS = -g
TITLE = "Programmazione su Reti -- G. Persiano giuper@dia.unisa.it"

PROG = server client d_double.so d_long.so
CLEANFILES = server.o client.o xdr_universal.o search.o tipo.o *.so

all: ${PROG}

lib: d_double.so d_long.so 

server: server.o xdr_universal.o
	${CC} ${CFLAGS} -o $@ $^

client: client.o xdr_universal.o  search.o tipo.o
	${CC} -rdynamic ${CFLAGS} -o $@ $^ -ldl

d_double.so: d_double.c
	${CC} -shared ${CFLAGS} -o $@ $^

d_long.so: d_long.c
	${CC} -shared ${CFLAGS} -o $@ $^

clean:
	rm -f ${PROG} ${CLEANFILES}

#per costruire gli html
html:
	for i in *.[ch]; \
		do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done


