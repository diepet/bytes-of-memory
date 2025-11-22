PROG =  server client
CLEAN_FILES = *o tmp *~ HTML/*
CFLAGS = -ggdb        
CFLAGS = -ggdb -DDEBUG

SOURCEGEN = parole_xdr.c parole_clnt.c parole_svc.c
FILTRI = parole_xdr.o
PROCEDURE_CLI = parole_clnt.o 
PROCEDURE_SER = procedure_server.o
TITLE = "Programmazione su Reti"

all: ${PROG}

clean:
	rm -f ${PROG} ${CLEAN_FILES} ${SOURCEGEN}

client: client.o $(PROCEDURE_CLI) $(FILTRI)
	gcc $(CFLAGS) -o $@ $^

server: parole_svc.o $(PROCEDURE_SER) $(FILTRI)
	gcc $(CFLAGS) -o $@ $^

$(SOURCEGEN): parole.x
	rpcgen $^

html:
	mkdir -p HTML
	for i in *.[ch]; \
                do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done

