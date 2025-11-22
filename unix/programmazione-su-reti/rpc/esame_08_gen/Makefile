all: client server

client: minimail_clnt.c client.c minimail_xdr.c
	gcc minimail_clnt.c client.c minimail_xdr.c -o client -lnsl -ggdb

server: procedure_server.c minimail_svc.c minimail_xdr.c 
	gcc procedure_server.c minimail_svc.c minimail_xdr.c -o server -lnsl -ggdb

minimail_clnt.c minimail_svc.c: minimail.x
	rpcgen minimail.x

clean: 
	rm -f minimail_clnt.c minimail_svc.c minimail.h server client *~
