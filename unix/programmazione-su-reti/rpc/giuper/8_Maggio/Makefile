PROG   = counter_server counter_client
SOURCE = counter_server.c counter_client.c
TITLE  = "Programmazione su Reti -- G. Persiano giuper@dia.unisa.it"

CLEANFILE =  *o tmp *html
CFLAG = -g 

all: ${PROG} 

html: counter_server.c.html counter_client.c.html counter.h.html
	
clean:
	rm -f ${PROG} ${CLEANFILE} HTML/*
	
counter_server: counter_server.c counter.h
	gcc $(CFLAG) counter_server.c -o $@

counter_client: counter_client.c counter.h
	gcc $(CFLAG) counter_client.c -o $@

counter_server.c.html: counter_server.c
	enscript -Ec -Whtml -C -J $(TITLE) --color -p $@ $^
	mkdir -p HTML
	mv $@ HTML
	
counter_client.c.html: counter_client.c
	enscript -Ec -Whtml -C -J $(TITLE) --color -p $@ $^ 
	mkdir -p HTML
	mv $@ HTML

counter.h.html: counter.h
	enscript -Ec -Whtml -C -J $(TITLE) --color -p $@ $^ 
	mkdir -p HTML
	mv $@ HTML
