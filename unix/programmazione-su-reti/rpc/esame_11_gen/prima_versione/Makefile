PROG =  server client
CLEAN_FILES = *o tmp *~ HTML/*
CFLAGS = -ggdb        
CFLAGS = -ggdb -DDEBUG

SOURCEGEN = db_xdr.c db_clnt.c db_svc.c
FILTRI = db_xdr.o
PROCEDURE_CLI = db_clnt.o 
PROCEDURE_SER = procedure_server.o
TITLE = "Programmazione su Reti"

all: ${PROG}

clean:
	rm -f ${PROG} ${CLEAN_FILES} ${SOURCEGEN}

client: client.o $(PROCEDURE_CLI) $(FILTRI)
	gcc $(CFLAGS) -o $@ $^

server: db_svc.o $(PROCEDURE_SER) $(FILTRI)
	gcc $(CFLAGS) -o $@ $^

$(SOURCEGEN): db.x
	rpcgen $^

html:
	mkdir -p HTML
	for i in *.[ch]; \
                do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done

