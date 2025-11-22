SOURCECLIENT = shared_client.c
SOURCESERVER = shared_server.c
PROGCLIENT = client
PROGSERVER = server
CFLAGS = -ggdb
CC = gcc

all: ${PROGCLIENT} ${PROGSERVER}

# prime due regole superflue

myfunc.o: myfunc.c myfunc.h
	${CC} ${CLAFG} -c myfunc.c

${PROGCLIENT}: ${SOURCECLIENT} myfunc.o shared_var.h
	${CC} ${CFLAGS} -o ${PROGCLIENT} ${SOURCECLIENT} myfunc.o

${PROGSERVER}: ${SOURCESERVER} myfunc.o shared_var.h
	${CC} ${CFLAGS} -o ${PROGSERVER} ${SOURCESERVER} myfunc.o

clean:
	rm -f ${PROGCLIENT} ${PROGSERVER}
