CC = gcc
CFLAGS = -ggdb -DDEBUG
CFLAGS_SO = -ggdb -rdynamic -DDEBUG -ldl
TITLE = "Universal RPC Client-Server"

PROG = server client
CLEANFILES = *.o *.so
OBJFILES = universal.o list.o service.o univ_cli_ser.o

LIB_PROC_PATH = ./lib_procs
LIB_D_TYPES_PATH = ./lib_d_types

all: ${PROG}

list.o: list.c list.h
	${CC} ${CFLAGS} -c list.c

service.o: service.c service.h
	${CC} ${CFLAGS} -c service.c

universal.o: universal.c universal.h
	${CC} ${CFLAGS} -c universal.c

univ_cli_ser.o: univ_cli_ser.c univ_cli_ser.h
	${CC} ${CFLAGS} -c univ_cli_ser.c

server.o: server.c server.h
	${CC} ${CFLAGS} -c server.c

client.o: client.c client.h
	${CC} ${CFLAGS} -c client.c

server: server.o ${OBJFILES}
	${CC} ${CFLAGS_SO} -o $@ $^

client: client.o  ${OBJFILES}
	${CC} ${CFLAGS_SO} -o $@ $^

clean:
	rm -f ${PROG} ${CLEANFILES}

#per costruire gli html
html:
	for i in *.[ch]; \
		do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done

procs:
	cd ${LIB_PROC_PATH}
	make 
	cd ..

dtypes:
	make ${LIB_D_TYPES_PATH}/Makefile

cleanprocs:
	rm -f ${LIB_PROC_PATH}/*.so

cleandtypes:
	rm -f ${LIB_D_TYPES_PATH}/*.so
