SOURCECLIENT = client.c
SOURCESERVER = server.c
PROGCLIENT = client
PROGSERVER = server
CFLAGS = -ggdb
CC = gcc

all: ${PROGCLIENT} ${PROGSERVER}

# prime due regole superflue

myfunc.o: myfunc.c myfunc.h
	${CC} ${CLAFG} -c myfunc.c

zodiac.o: zodiac.c zodiac.h
	${CC} ${CLAFG} -c zodiac.c

${PROGCLIENT}: ${SOURCECLIENT} myfunc.o zodiac.o
	${CC} ${CFLAGS} -o ${PROGCLIENT} ${SOURCECLIENT} myfunc.o zodiac.o

${PROGSERVER}: ${SOURCESERVER} myfunc.o zodiac.o
	${CC} ${CFLAGS} -o ${PROGSERVER} ${SOURCESERVER} myfunc.o zodiac.o

clean:
	rm -f ${PROGCLIENT} ${PROGSERVER}
