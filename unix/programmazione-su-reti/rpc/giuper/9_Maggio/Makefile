TITLE     = "Programmazione su Reti -- G. Persiano giuper@dia.unisa.it"
PROG      = counter_server counter_client
CLEANFILE = *o tmp *html
CFLAGS    = -g

all: ${PROG} html

clean:
	rm -f ${PROG} ${CLEANFILE}
	
html: counter_server.c.html counter_client.c.html counter.h.html xdr_filters.c.html

counter_server: counter_server.c counter.h xdr_filters.o
	gcc $(CFLAGS) xdr_filters.o counter_server.c -o $@

counter_client: counter_client.c counter.h xdr_filters.o
	gcc $(CFLAGS) xdr_filters.o counter_client.c -o $@

counter_server.c.html: counter_server.c
	enscript -Ec -Whtml -C -J $(TITLE) --color -p $@ $^
	
counter_client.c.html: counter_client.c
	enscript -Ec -Whtml -C -J $(TITLE) --color -p $@ $^ 

counter.h.html: counter.h
	enscript -Ec -Whtml -C -J $(TITLE) --color -p $@ $^ 

xdr_filters.c.html: xdr_filters.c
	enscript -Ec -Whtml -C -J $(TITLE) --color -p $@ $^ 
