CC = gcc
CFLAGS = -ggdb -DDEBUG
TITLE = "Universal RPC Client-Server"

PROG = d_int.so d_long.so d_double.so d_string.so d_op_service.so
CLEANFILES = *.so

all: ${PROG}

d_int.so: d_int.c
	${CC} -shared ${CFLAGS} -o $@ $^

d_long.so: d_long.c
	${CC} -shared ${CFLAGS} -o $@ $^

d_double.so: d_double.c
	${CC} -shared ${CFLAGS} -o $@ $^

d_string.so: d_string.c
	${CC} -shared ${CFLAGS} -o $@ $^

d_op_service.so: d_op_service.c
	${CC} -shared ${CFLAGS} -o $@ $^

clean:
	rm -f ${CLEANFILES}

#per costruire gli html
html:
	for i in *.[ch]; \
		do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done


