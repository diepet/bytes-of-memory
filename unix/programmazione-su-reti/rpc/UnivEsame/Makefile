CC = gcc
#CFLAGS = -ggdb -DDEBUG
#CFLAGS_SO = -ggdb -rdynamic -DDEBUG -ldl
CFLAGS = -ggdb
CFLAGS_SO = -ggdb -rdynamic -ldl
TITLE = "Universal RPC Client-Server"

PROG = server client
CLEANFILES = *.o *.so
OBJFILES = list.o service_t.o shared_obj_t.o d_type.o
SO_PROC_SOURCES = counter.c
SO_PROC_FILE = counter.so
SO_D_TYPES_FILES = d_long.so d_void.so d_string.so

all: ${PROG}

list.o: list.c list.h
	${CC} ${CFLAGS} -c list.c

service_t.o: service_t.c service_t.h
	${CC} ${CFLAGS} -c service_t.c

shared_obj_t.o: shared_obj_t.c shared_obj_t.h
	${CC} ${CFLAGS} -c shared_obj_t.c

d_type.o: d_type.c d_type.h
	${CC} ${CFLAGS} -c d_type.c

server.o: server.c universal.h
	${CC} ${CFLAGS} -c server.c

client.o: client.c client.h universal.h
	${CC} ${CFLAGS} -c client.c

d_void.so: d_void.c
	${CC} -shared ${CFLAGS} -o $@ $^

d_long.so: d_long.c
	${CC} -shared ${CFLAGS} -o $@ $^

d_string.so: d_string.c
	${CC} -shared ${CFLAGS} -o $@ $^

${SO_PROC_FILE}: ${SO_PROC_SOURCES}
	${CC} -shared ${CFLAGS} -o $@ $^

server: server.o ${OBJFILES} ${SO_PROC_FILE} ${SO_D_TYPES_FILES}
	${CC} ${CFLAGS_SO} -o $@ ${OBJFILES} server.o

client: client.o  ${OBJFILES} ${SO_D_TYPES_FILES}
	${CC} ${CFLAGS_SO} -o $@ ${OBJFILES} client.o

clean:
	rm -f ${PROG} ${CLEANFILES}

#per costruire gli html
html:
	for i in *.[ch]; \
		do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done
