SOURCECLIENT = main_client.c
SOURCESERVER = main_server.c
PROGCLIENT = impicct
PROGSERVER = server
CFLAGS = -ggdb
CC = gcc

all: ${PROGCLIENT} ${PROGSERVER}

# prime due regole superflue

myfunc.o: myfunc.c myfunc.h
	${CC} ${CLAFG} -c myfunc.c

impic_server.o: impic_server.c impic_server.h
	${CC} ${CLAFG} -c impic_server.c

${PROGCLIENT}: ${SOURCECLIENT} myfunc.o impicct.h
	${CC} ${CFLAGS} -o ${PROGCLIENT} ${SOURCECLIENT} myfunc.o

${PROGSERVER}: ${SOURCESERVER} myfunc.o impic_server.o impicct.h
	${CC} ${CFLAGS} -o ${PROGSERVER} ${SOURCESERVER} myfunc.o impic_server.o

clean:
	rm -f ${PROGCLIENT} ${PROGSERVER}
