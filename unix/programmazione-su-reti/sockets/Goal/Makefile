SOURCECLIENT = cronist.c
SOURCECLIENT2 = goal.c
SOURCESERVER = goalserver.c
PROGCLIENT = cronist
PROGCLIENT2 = goal
PROGSERVER = server
CFLAGS = -ggdb
CC = gcc

all: ${PROGCLIENT} ${PROGCLIENT2} ${PROGSERVER}

# prime due regole superflue

myfunc.o: myfunc.c myfunc.h
	${CC} ${CLAFG} -c myfunc.c

clientlist.o: clientlist.c clientlist.h myfunc.o
	${CC} ${CLAFG} -c clientlist.c myfunc.o

${PROGCLIENT}: ${SOURCECLIENT} goal.h myfunc.o
	${CC} ${CFLAGS} -o ${PROGCLIENT} ${SOURCECLIENT} myfunc.o

${PROGCLIENT2}: ${SOURCECLIENT2} goal.h myfunc.o
	${CC} ${CFLAGS} -o ${PROGCLIENT2} ${SOURCECLIENT2} myfunc.o

${PROGSERVER}: ${SOURCESERVER} goal.h goalserver.h myfunc.o clientlist.o
	${CC} ${CFLAGS} -o ${PROGSERVER} ${SOURCESERVER} myfunc.o clientlist.o

clean:
	rm -f ${PROGCLIENT} ${PROGSERVER} ${PROGCLIENT2}
