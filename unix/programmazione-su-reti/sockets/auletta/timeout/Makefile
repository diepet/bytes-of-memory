PROGS =  server client_sel client_opt client_alrm 
CFLAGS = -g
CC = gcc
CLEANFILES = client_sel.o client_opt.o client_alrm.o client.o server.o dg_clisel.o dg_cliopt.o dg_clialrm.o dg_echowait.o error.o readable_timeo.o

all: ${PROGS}

error.o: error.c
	${CC} ${CFLAGS} -c error.c

readable_timeo.o: readable_timeo.c
	${CC} ${CFLAGS} -c readable_timeo.c

dg_echowait.o: dg_echowait.c
	${CC} ${CFLAGS} -c dg_echowait.c

dg_clisel.o: dg_clisel.c 
	${CC} ${CFLAGS} -c dg_clisel.c

dg_cliopt.o: dg_cliopt.c 
	${CC} ${CFLAGS} -c dg_cliopt.c

dg_clialrm.o: dg_clialrm.c 
	${CC} ${CFLAGS} -c dg_clialrm.c

server:  server.o dg_echowait.o error.o
	${CC} -o $@ $^

client_sel:  client.o dg_clisel.o error.o readable_timeo.o
	${CC} -o $@ $^

client_opt:  client.o dg_cliopt.o error.o 
	${CC} -o $@ $^

client_alrm:  client.o dg_clialrm.o error.o 
	${CC} -o $@ $^

clean:
	rm -f ${PROGS} ${CLEANFILES}

