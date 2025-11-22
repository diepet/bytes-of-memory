#include <rpc/rpc.h>
#include <sys/socket.h>
#include <time.h>
#include <netdb.h>
#include <dlfcn.h> //per dlopen
#include <stdio.h>
#include <fcntl.h>
#include "universal.h"
#include "client.h"

static const char RMV_ALL[] = "all";

static void _PrintUsage(char *name_exe);
static CLIENT *_ConnectClientRPC(char *server_name);
static void _PrintListServices(list *listsvc);
static char *_GetStringAndAllocate(FILE *fp);
static void _GetSharedObjectFromServer(CLIENT *client, char *so_filename);
static int _UploadFileToServer(CLIENT *client, char *so_filename, 
			       char *password);
static void _RemoveServicesFromServer(CLIENT *client, rmv_services_t *rmv);

service_t *_SearchServiceByNumber(list *all_svcs, u_long svc_searched);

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
   
    if(argc == 4 && argv[1][0] == 'a') {

// argv: 0    1    2           3
//     client a <server> <shared object>

	add_services_t add_svcs;
	add_reply_t reply;
	file_t so;
	char **so_to_upload;

	if(!MakeFileType(CLIENT_SO_DIR, argv[3], &add_svcs.so)) {
	    fprintf(stderr, "open error %s\n", argv[3]);
	    exit(1);
	}

	client = _ConnectClientRPC(argv[2]);

	printf("Get Password: ");
	add_svcs.password = _GetStringAndAllocate(stdin);
	add_svcs.so_filename = argv[3];
	
	
	InitReply(&reply);

	if((clnt_stat = clnt_call(client, ADD_SERVICES,
				  (xdrproc_t) xdr_add_services_t, 
				  (char *) &add_svcs,
				  (xdrproc_t) xdr_add_reply_t, (char *) &reply,
				  pertry_timeout)) != RPC_SUCCESS) {
	    clnt_perror(client, "rpc");
	    exit(-1);	    
	}

	PrintAddReply(&reply);

	for_each_obj_in_list(so_to_upload, reply.missing_so)
	    if(!_UploadFileToServer(client, *so_to_upload, 
				    add_svcs.password)) {
		fprintf(stderr, "Upload %s failed\n", *so_to_upload);
		exit(1);
	    }

	free(add_svcs.password);
	free(add_svcs.so.content);
	free(reply.msg);
	DestroyList(&reply.missing_so);

    } else if((argc == 4 || argc == 5) && argv[1][0] == 'r') {

// argv: 0    1    2             3             4
//     client r <server> <number of service> [all]
	rmv_services_t rmv;

	client = _ConnectClientRPC(argv[2]);

	printf("Get Password: ");
	rmv.password = _GetStringAndAllocate(stdin);
	rmv.svc = atol(argv[3]);
	if(argc == 5 && !strcmp(argv[4], RMV_ALL))
	    rmv.remove_all = 1;
	else
	    rmv.remove_all = 0;

	_RemoveServicesFromServer(client, &rmv);

	free(rmv.password);

    } else if(argc == 3 && argv[1][0] == 'c') {

// argv: 0    1    2
//     client c <server>
	passwords_t pp;
	char *reply = NULL;	

	client = _ConnectClientRPC(argv[2]);

	printf("Get old password: ");
	pp.old_password = _GetStringAndAllocate(stdin);
	printf("Get new password: ");
	pp.new_password = _GetStringAndAllocate(stdin);

	if((clnt_stat = clnt_call(client, CHANGE_PASSWD,
				  (xdrproc_t) xdr_passwords_t, (char *) &pp,
				  (xdrproc_t) xdr_wrapstring, (char *) &reply,
				  pertry_timeout)) != RPC_SUCCESS) {
	    clnt_perror(client, "rpc");
	    exit(-1);	    
	}

	printf("%s", reply);

	free(pp.old_password);
	free(pp.new_password);
	free(reply);

    } else if(argc == 3 && argv[1][0] == 'l') {

// argv: 0    1    2
//     client l <server>

	list listsvc;
	char buffer[BUFFERSIZE];
	u_long n_svc;
	service_t *chosen_svc;
	d_type *input_type, *output_type;
	char *ptr_in, *ptr_out;

	client = _ConnectClientRPC(argv[2]);

	InitList(&listsvc, sizeof(shared_obj_t), (new_proc_t) NewSharedObjType,
		 DestroySharedObjType, (xdrproc_t) xdr_shared_obj_t);
	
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
	    
	_PrintListServices(&listsvc);

	printf("Choose a service (number): ");
	n_svc = atol(fgets(buffer, BUFFERSIZE, stdin));

	if( (chosen_svc = _SearchServiceByNumber(&listsvc, n_svc)) == NULL) {
	    fprintf(stderr, "Service not present\n");
	    exit(0);
	}
	
	if(!FileExists(CLIENT_SO_DIR, chosen_svc->so_in))
	    _GetSharedObjectFromServer(client, chosen_svc->so_in);

	if(!FileExists(CLIENT_SO_DIR, chosen_svc->so_out))
	    _GetSharedObjectFromServer(client, chosen_svc->so_out);
	
	input_type  = MakeDynamicType(CLIENT_SO_DIR, chosen_svc->so_in);
	output_type = MakeDynamicType(CLIENT_SO_DIR, chosen_svc->so_out);
	
	ptr_in = (*(input_type->new))();
	printf("GET INPUT:\n\n");
	(*(input_type->scan))(stdin, ptr_in);

	ptr_out = (*(output_type->new))();
	
	if((clnt_stat = clnt_call(client, n_svc,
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

    } else if(argc == 4 && argv[1][0] == 'g') {

// argv: 0    1    2           3
//     client g <server> <shared object>
	client = _ConnectClientRPC(argv[2]);

	_GetSharedObjectFromServer(client, argv[3]);

    } else if(argc == 4 && argv[1][0] == 's') {

// argv: 0    1    2           3
//     client s <server> <shared object>

	char *password;

	client = _ConnectClientRPC(argv[2]);

	printf("Get Password: ");
	password = _GetStringAndAllocate(stdin);
	_UploadFileToServer(client, argv[3], password);

    } else {
	_PrintUsage(argv[0]);
	exit(1);
    }
}

static void _PrintUsage(char *name_exe)
{
    printf("\nUniversal Client\n");
    printf("Usage:\n");
    printf("%s l <server address>\n", name_exe);
    printf("%s a <server address> <shared object>\n", name_exe);
    printf("%s r <server address> <svc num> [%s]\n", name_exe, RMV_ALL);
    printf("%s c <server address>\n\n", name_exe);
    printf("%s g <server address> <shared object>\n", name_exe);
    printf("%s s <server address> <shared object>\n", name_exe);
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
    if((transp = clnttcp_create(&serv, UNIV_PROG, UNIV_VERS,
                                &sock, 0, 0)) == NULL) {
        clnt_pcreateerror("connection error\n");
        exit(1);
    }

    return transp;
}

static void _PrintListServices(list *all_svcs)
{
    shared_obj_t *so;
    node_pointer np;

    for(np = FirstNode(all_svcs); np; np = NextNode(np)) 
    	PrintSharedObjType(np->obj);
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

static void _GetSharedObjectFromServer(CLIENT *client, char *so_filename)
{
    get_reply_t reply;
    char so[MAXFILENAME];
    int fd;    
    enum clnt_stat clnt_stat;
    struct timeval pertry_timeout;
    
    pertry_timeout.tv_sec = 200;
    pertry_timeout.tv_usec = 0;
   
    printf("Request downloading for %s...\n", so_filename);

    InitGetReply(&reply);

    if((clnt_stat = clnt_call(client, GET_SO,
			      (xdrproc_t) xdr_wrapstring, 
			      (char *) &so_filename,
			      (xdrproc_t) xdr_get_reply_t, (char *) &reply,
			      pertry_timeout)) != RPC_SUCCESS) {
	clnt_perror(client, "rpc");
	exit(-1);
    }

    if(reply.so.size > 0) {
	sprintf(so, "%s%s", CLIENT_SO_DIR, so_filename);
	if((fd = open(so, O_CREAT | O_WRONLY, 0755)) == -1) {
	    fprintf(stderr, "open error %s in _GetSharedObjectFromServer\n", 
		    so);
	    perror("");
	    exit(1);
	}
	if(write(fd, reply.so.content, reply.so.size) != reply.so.size) {
	    fprintf(stderr, "write error in _GetSharedObjectFromServer\n");
	    exit(1);
	}
	
	free(reply.so.content);
	close(fd);
	
	printf("Download %s complete!\n", so_filename);
    } else printf("%s\n", reply.msg);
}

static int _UploadFileToServer(CLIENT *client, char *so_filename, 
			       char *password)
{
    send_so_t sending;
    send_so_reply_t reply = { NULL, 0 };
    enum clnt_stat clnt_stat;
    struct timeval pertry_timeout;
    
    pertry_timeout.tv_sec = 200;
    pertry_timeout.tv_usec = 0;

    if(!MakeFileType(CLIENT_SO_DIR, so_filename, &sending.so)) {
	fprintf(stderr, "Open error %s%s\n", CLIENT_SO_DIR, so_filename);
	exit(1);
    }
    sending.password = password;
    sending.filename = so_filename;

    if((clnt_stat = clnt_call(client, SEND_SO,
			      (xdrproc_t) xdr_send_so_t,
			      (char *) &sending,
			      (xdrproc_t) xdr_send_so_reply_t,
			      (char *) &reply,
				      pertry_timeout)) != RPC_SUCCESS) {
	clnt_perror(client, "rpc");
	exit(-1);	    
    }

    free(sending.so.content);
    
    printf("%s\n", reply.msg);

    return reply.result;
}

static void _RemoveServicesFromServer(CLIENT *client, rmv_services_t *rmv)
{
    enum clnt_stat clnt_stat;
    struct timeval pertry_timeout;
    char *reply = NULL;
    
    pertry_timeout.tv_sec = 200;
    pertry_timeout.tv_usec = 0;
    
    if((clnt_stat = clnt_call(client, REMOVE_SERVICE,
			      (xdrproc_t) xdr_rmv_services_t, 
			      (char *) rmv,
			      (xdrproc_t) xdr_wrapstring, (char *) &reply,
			      pertry_timeout)) != RPC_SUCCESS) {
	clnt_perror(client, "rpc");
	exit(-1);	    
    }

    printf("%s", reply);
    free(reply);
}

service_t *_SearchServiceByNumber(list *all_svcs, u_long svc_searched)
{
    node_pointer np;
    shared_obj_t *curr_so;
    service_t *svc;
    int found = 0;

    for(np = FirstNode(all_svcs); np; np = NextNode(np)) {
	
	curr_so = GetObjOfNode(np);

	for_each_obj_in_list(svc, curr_so->list_svc)
	    if(svc->number == svc_searched) return svc;       
    }
    
    return NULL;
}
