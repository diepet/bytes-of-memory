all: client server

client: msg_clnt.c client.c
	cc msg_clnt.c client.c -o client -lnsl

server: procedure_server.c msg_svc.c 
	cc procedure_server.c msg_svc.c  -o server -lnsl

msg_clnt.c msg_svc.c: msg.x
	rpcgen msg.x

clean: 
	rm -f msg_clnt.c msg_svc.c msg.h server client
