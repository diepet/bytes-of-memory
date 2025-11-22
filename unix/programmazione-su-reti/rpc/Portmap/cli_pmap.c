#include <stdio.h>
#include <netdb.h>
#include <netinet/in.h>
#include <rpc/rpc.h>
#include <rpc/pmap_prot.h>
#include <rpc/pmap_clnt.h>

struct pmaplist *GetMaps(char *server_name);
u_short GetPort(char *server_name, u_long prognum, u_long versnum,
		u_long protocol);
char *NameProgramByNumber(u_long num_prog);

int main(int argc, char *argv[])
{
    if(argc <= 2) {
	printf("Usage:\n");
	printf("%s l <server address>\n", argv[0]);
	printf("%s p <prognum> <versnum> <proto> <server address>\n", argv[0]);
	exit(1);
    }

    if(argc == 3 && argv[1][0] == 'l') {
// argv:    0     1        2
//       cli_addr l <server address>
	struct pmaplist *pml;
	struct rpcent *ent;

	if(!(pml = GetMaps(argv[2]))) {
	    printf("Port mapper or host not actived\n");
	    exit(1);
	}
	printf("program\tvers\tproto\tport\n");
	while(pml) {
	    printf("%ld\t%ld\t%s\t%ld\t%s\n",
		   pml->pml_map.pm_prog,
		   pml->pml_map.pm_vers,
		   (pml->pml_map.pm_prot == IPPROTO_TCP) ? "tcp" : "udp",
		   pml->pml_map.pm_port,
		   NameProgramByNumber(pml->pml_map.pm_prog));
	    pml = pml->pml_next;
	}
    } else if(argc == 6 && argv[1][0] == 'p') {
// argv:    0     1         2                3           4       5
//       cli_addr p <program number> <version number> <proto> <server>
	u_long prognum = atol(argv[2]);
	u_long versnum = atol(argv[3]);
	u_long proto;
	u_short port_number;
	char *prog_name;

	if(strcmp("tcp", argv[4]) == 0)
	    proto = IPPROTO_TCP;
	else
	    proto = IPPROTO_UDP;

	if(port_number = GetPort(argv[5], prognum, versnum, proto)) {
	    if(prog_name = NameProgramByNumber(prognum)) 
		printf("Program:%s\n", prog_name);
	    printf("Port Number:%d\n", port_number);		   
	} else {
	    clnt_pcreateerror("Getting port");
	    exit(1);
	}	
    } else {
	printf("Usage:\n");
	printf("%s l <server address>\n", argv[0]);
	printf("%s p <prognum> <versnum> <proto> <server address>\n", argv[0]);
	exit(1);
    }

    return 0;
}

struct pmaplist *GetMaps(char *server_name)
{
    struct hostent *hp;
    struct sockaddr_in serv;

    if((hp = gethostbyname(server_name)) == NULL) {
	fprintf(stderr, "server not existing\n");
	exit(1);
    }
    bcopy(hp->h_addr, &serv.sin_addr, hp->h_length);
    serv.sin_family = AF_INET;
    serv.sin_port = 111;

    return pmap_getmaps(&serv);
}

u_short GetPort(char *server_name, u_long prognum, u_long versnum,
		u_long protocol)
{
    struct hostent *hp;
    struct sockaddr_in serv;

    if((hp = gethostbyname(server_name)) == NULL) {
	fprintf(stderr, "server not existing\n");
	exit(1);
    }
    bcopy(hp->h_addr, &serv.sin_addr, hp->h_length);
    serv.sin_family = AF_INET;
    serv.sin_port = 111;

    return pmap_getport(&serv, prognum, versnum, protocol);
}

char *NameProgramByNumber(u_long num_prog)
{
    struct rpcent *ent;

    if(ent = getrpcbynumber((int) num_prog))
	return ent->r_name;
    else
	return NULL;
}



