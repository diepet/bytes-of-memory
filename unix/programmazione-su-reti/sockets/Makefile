SOURCECLIENT = echoclient.c
SOURCESERVER = echoserver.c
PROGCLIENT = client
PROGSERVER = server
CFLAGS = -ggdb
CC = gcc

all: ${PROGCLIENT} ${PROGSERVER}

# prime due regole superflue

myfunc.o: myfunc.c myfunc.h
	${CC} ${CLAFG} -c myfunc.c

${PROGCLIENT}: ${SOURCECLIENT} myfunc.o
	${CC} ${CFLAGS} -o ${PROGCLIENT} ${SOURCECLIENT} myfunc.o

${PROGSERVER}: ${SOURCESERVER} myfunc.o
	${CC} ${CFLAGS} -o ${PROGSERVER} ${SOURCESERVER} myfunc.o

clean:
	rm -f ${PROGCLIENT} ${PROGSERVER}
