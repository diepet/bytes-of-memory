PROG =  server client
CLEAN_FILES = *o tmp *~ HTML/*
CFLAGS = -g          #se non vogliamo informazioni di debug
CFLAGS = -g -DDEBUG  #se vogliamo informazioni di debug

FILTRI = xdr_Stringa.o xdr_NuovaDataIn.o xdr_PrenotazioneIn.o xdr_CercaIn.o
PROCEDURE = NuovaData.o Lista.o Disponibili.o Prenota.o Cerca.o
TITLE = "Programmazione su Reti -- G. Persiano giuper@dia.unisa.it"

all: ${PROG}

clean:
	rm -f ${PROG} ${CLEAN_FILES} ${FILTRI} ${PROCEDURE}

client: client.o $(FILTRI)
	gcc -o client $(CFLAGS) client.o $(FILTRI)

server: server.o $(PROCEDURE) $(FILTRI)
	gcc -o server $(CFLAGS) server.o $(PROCEDURE) $(FILTRI)

html: 
	mkdir -p HTML
	for i in *.[ch]; \
		do enscript -Ec -Whtml -C -J ${TITLE} --color -p HTML/$$i.html $$i; done
