CC = gcc
CFLAGS = -ggdb -I .. -DDEBUG
TITLE = "Universal RPC Client-Server"

PROG = converters.so counter.so strings_proc.so
CLEANFILES = *.so

all: ${PROG}

converters.so: converters.c
	${CC} -shared ${CFLAGS} -o $@ $^

counter.so: counter.c
	${CC} -shared ${CFLAGS} -o $@ $^

strings_proc.so: strings_proc.c
	${CC} -shared ${CFLAGS} -o $@ $^

clean:
	rm -f ${CLEANFILES}

#per costruire gli html
html:
	for i in *.[ch]; \
		do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done


