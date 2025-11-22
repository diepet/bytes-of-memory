CC = gcc
#CFLAGS = -ggdb -DDEBUG -Wall
#CFLAGS_SO = -ggdb -rdynamic -DDEBUG -ldl -Wall
CFLAGS = -ggdb -Wall
CFLAGS_SO = -ggdb -rdynamic -ldl - Wall
TITLE = "Universal RPC Client-Server"

PROG = server client
CLEANFILES = *.o *.so
OBJFILES = list.o service_t.o shared_obj_t.o add_services_t.o add_reply_t.o file_t.o get_reply_t.o send_so_t.o send_so_reply_t.o rmv_services_t.o passwords_t.o d_type.o

LIB_PROC_PATH = ./lib_procs
LIB_D_TYPES_PATH = ./lib_d_types

all: ${PROG}

list.o: list.c list.h
	${CC} ${CFLAGS} -c list.c

service_t.o: service_t.c service_t.h
	${CC} ${CFLAGS} -c service_t.c

shared_obj_t.o: shared_obj_t.c shared_obj_t.h
	${CC} ${CFLAGS} -c shared_obj_t.c

add_services_t.o: add_services_t.c add_services_t.h
	${CC} ${CFLAGS} -c add_services_t.c

add_reply_t.o: add_reply_t.c add_reply_t.h
	${CC} ${CFLAGS} -c add_reply_t.c

file_t.o: file_t.c file_t.h
	${CC} ${CFLAGS} -c file_t.c

get_reply_t.o: get_reply_t.c get_reply_t.h
	${CC} ${CFLAGS} -c get_reply_t.c

send_so_t.o: send_so_t.c send_so_t.h
	${CC} ${CFLAGS} -c send_so_t.c

send_so_reply_t.o: send_so_reply_t.c send_so_reply_t.h
	${CC} ${CFLAGS} -c send_so_reply_t.c

rmv_services_t.o: rmv_services_t.c rmv_services_t.h
	${CC} ${CFLAGS} -c rmv_services_t.c

passwords_t.o: passwords_t.c passwords_t.h
	${CC} ${CFLAGS} -c passwords_t.c

d_type.o: d_type.c d_type.h
	${CC} ${CFLAGS} -c d_type.c

server.o: server.c server.h universal.h
	${CC} ${CFLAGS} -c server.c

client.o: client.c client.h universal.h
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
