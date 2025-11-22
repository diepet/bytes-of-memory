CC = gcc
CFLAGS = -ggdb -DDEBUG
TITLE = "Programmazione su Reti -- Interfaccia al portmap"

PROG = cli_pmap
CLEANFILES = cli_pmap

all: ${PROG}

cli_pmap.o: cli_pmap.c
	${CC} ${CFLAGS} -c cli_pmap.c

cli_pmap: cli_pmap.o
	${CC} ${CFLAGS} -o $@ $^

clean:
	rm -f ${PROG} ${CLEANFILES}

#per costruire gli html
html:
	for i in *.[ch]; \
		do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done


