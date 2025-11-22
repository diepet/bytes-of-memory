CC = gcc
CFLAGS = -ggdb -DDEBUG
TITLE = "Universal RPC Client-Server"

PROG = euro_in_lire.so
CLEANFILES = *.so

all: ${PROG}

euro_in_lire.so: euro_in_lire.c
	${CC} -shared ${CFLAGS} -o $@ $^

clean:
	rm -f ${CLEANFILES}

#per costruire gli html
html:
	for i in *.[ch]; \
		do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done


