#include <rpc/rpc.h>
#include <sys/socket.h>
#include <time.h>
#include <netdb.h>
#include <dlfcn.h> //per dlopen
#include <stdio.h>
#include <fcntl.h>
#include "universal.h"

#define BUFFERSIZE 512
#define INFILE "xxx.in"
#define OUTFILE "xxx.out"

static void _CallRemoteProcedure(CLIENT *client, ulong proc_num, 
				 char *so_in, char *so_out);
static void _PrintUsage(char *name_exe);
static CLIENT *_ConnectClientRPC(char *server_name);
static void _PrintListServices(list *listsvc);
static char *_GetStringAndAllocate(FILE *fp);
service_t *_SearchServiceByNumber(list *all_svcs, u_long svc_searched);
service_t *_SearchServiceByCode(list *list_svcs, char *svc_code_searched);

static char *_chomp(char *str);

int main(int argc, char *argv[])
{
    CLIENT *client;
    struct timeval pertry_timeout;
    enum clnt_stat clnt_stat;
    
    if(argc <= 2) {
	_PrintUsage(argv[0]);
	exit(1);
    }
    
    pertry_timeout.tv_sec = 200;
    pertry_timeout.tv_usec = 0;
   
    if(argc == 2) {
	FILE *in, *out;
	list listsvc;
	char buffer[BUFFERSIZE];
	u_long n_svc;
	service_t *chosen_svc;

	client = _ConnectClientRPC(argv[1]);

	InitList(&listsvc, sizeof(shared_obj_t), (new_proc_t) NewService,
		 DestroyService, (xdrproc_t) xdr_service_t);
	
	if((clnt_stat = clnt_call(client, LIST_SERVICES,
				  (xdrproc_t) xdr_void, NULL,
				  (xdrproc_t) xdr_list, (char *) &listsvc,
				  pertry_timeout)) != RPC_SUCCESS) {
	    clnt_perror(client, "rpc");	    
	    exit(-1);
	}

	if(GetNumberObjsIn(&listsvc) == 0) {
	    printf("List of services empty\n");
	    exit(0);
	}
	
	if((in = fopen(INFILE, "rb")) == NULL) {
	    fprintf(stderr, "Open error file %s\n", INFILE);
	    exit(1);
	}

	if((out = fopen(OUTFILE, "wb")) == NULL) {
	    fprintf(stderr, "Open error file %s\n", OUTFILE);
	    exit(1);
	}

	while(fgets(buffer, BUFFERSIZE, in)) {
	    n_svc = atol(buffer);
	    
	    if( !(chosen_svc = _SearchServiceByCode(&listsvc, code)) ) {
		fprintf(stderr, "Service not present\n");
		exit(0);
	    }
	    
	}    
	fclose(in);
	fclose(out);
    }
    
    if(argc == 3) {

// argv: 0        1             2
//     client <server> [code_svc | 'list']

	list listsvc;
	char buffer[BUFFERSIZE];
	u_long n_svc;
	service_t *chosen_svc;

	client = _ConnectClientRPC(argv[1]);

	InitList(&listsvc, sizeof(shared_obj_t), (new_proc_t) NewService,
		 DestroyService, (xdrproc_t) xdr_service_t);
	
	if((clnt_stat = clnt_call(client, LIST_SERVICES,
				  (xdrproc_t) xdr_void, NULL,
				  (xdrproc_t) xdr_list, (char *) &listsvc,
				  pertry_timeout)) != RPC_SUCCESS) {
	    clnt_perror(client, "rpc");
	    exit(-1);
	}

	if(GetNumberObjsIn(&listsvc) == 0) {
	    printf("List of services empty\n");
	    exit(0);
	}
	
	if(!strcmp(argv[2], "list")) {

	    _PrintListServices(&listsvc);
	    
	    printf("Choose a service (number): ");
	    fgets(buffer, BUFFERSIZE, stdin);
	    _chomp(buffer);
	} else {
	    strcpy(buffer, argv[2]);
	}
	    
	n_svc = atol(buffer);

	if( !(chosen_svc = _SearchServiceByNumber(&listsvc, n_svc)) &&
	    !(chosen_svc = _SearchServiceByCode(&listsvc, buffer)) ) {
	    fprintf(stderr, "Service not present\n");
	    exit(0);
	}

	_CallRemoteProcedure(client, chosen_svc->number, 
			     chosen_svc->so_in, chosen_svc->so_out);
	
    }
}

static void _CallRemoteProcedure(CLIENT *client, ulong proc_num, 
				 char *so_in, char *so_out)
{
    struct timeval pertry_timeout;
    enum clnt_stat clnt_stat;
    d_type *input_type, *output_type;
    char *ptr_in, *ptr_out;


    pertry_timeout.tv_sec = 200;
    pertry_timeout.tv_usec = 0;


    input_type  = MakeDynamicType("./", so_in);
    output_type = MakeDynamicType("./", so_out);
    
    ptr_in = (*(input_type->new))();
    printf("GET INPUT:\n\n");
    (*(input_type->scan))(stdin, ptr_in);
    
    ptr_out = (*(output_type->new))();
    
    if((clnt_stat = clnt_call(client, proc_num,
			      input_type->filter, ptr_in,
			      output_type->filter, ptr_out,
			      pertry_timeout)) != RPC_SUCCESS) {
	clnt_perror(client, "rpc");
	exit(-1);
    }
    
    printf("\nRESULT:\n\n"); 
    (*(output_type->print))(stdout, ptr_out); 
    printf("\n");
    
    (*(input_type->destroy))(ptr_in);
    (*(output_type->destroy))(ptr_out);
}

static void _PrintUsage(char *name_exe)
{
    printf("\nUniversal Client\n");
    printf("Usage:\n");
    printf("%s <server address>\n", name_exe);
    printf("%s <server address> list\n", name_exe);
    printf("%s <server address> [<service code>|<service number>]\n", name_exe);
}

static CLIENT *_ConnectClientRPC(char *server_name)
{
    CLIENT *transp;
    struct hostent *hp;
    struct sockaddr_in serv;
    int sock = RPC_ANYSOCK;

    if((hp = gethostbyname(server_name)) == NULL) {
        fprintf(stderr, "server not found\n");
        exit(1);
    }
    bcopy(hp->h_addr, &serv.sin_addr, hp->h_length);
    serv.sin_family = AF_INET;
    serv.sin_port = 0;
    if((transp = clnttcp_create(&serv, SERVER_PROG, SERVER_VERS,
                                &sock, 0, 0)) == NULL) {
        clnt_pcreateerror("connection error\n");
        exit(1);
    }

    return transp;
}

static void _PrintListServices(list *listsvc)
{
    service_t *svc;

    for_each_obj_in_list(svc, *listsvc)
	PrintService(svc);
}

static char *_GetStringAndAllocate(FILE *fp)
{
    char buff[256];
    char *p;
    int n;

    fgets(buff, 256, fp);
    buff[n = strlen(buff) - 1] = '\0';
    if(!(p = (char *) malloc(n * sizeof(char)))) {
        fprintf(stderr, "malloc error in _get_string_and_allocate\n");
        exit(1);
    }
    strcpy(p, buff);
    return p;
}

service_t *_SearchServiceByNumber(list *list_svcs, u_long svc_searched)
{
    service_t *svc;
    
    for_each_obj_in_list(svc, *list_svcs) {
	if(svc->number == svc_searched) break;
    }

    return svc;
}

service_t *_SearchServiceByCode(list *list_svcs, char *svc_code_searched)
{
    service_t *svc;
    
    for_each_obj_in_list(svc, *list_svcs) {
	if(!strcmp(svc->code, svc_code_searched)) break;
    }

    return svc;
}

static char *_chomp(char *str)
{
    str[strlen(str) - 1] = '\0';
    return str;
}
