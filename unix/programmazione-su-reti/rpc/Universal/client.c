#include <rpc/rpc.h>
#include <sys/socket.h>
#include <time.h>
#include <netdb.h>
#include <dlfcn.h> //per dlopen
#include <stdio.h>
#include <fcntl.h>
#include "universal.h"
#include "service.h"
#include "list.h"
#include "univ_cli_ser.h"
#include "client.h"

void PrintUsage(char *name_exe);
CLIENT *ConnectClientRPC(char *server_name);
void PrintListServices(list *listsvc);
char *GetStringAndAllocate(FILE *fp);
void GetSharedObjectFromServer(CLIENT *client, char *so_filename);
int UploadFileToServer(CLIENT *client, 
		       char *so_pathname, char *so_filename, 
		       u_long svc_ref, char *password,
		       int is_a_proc);
void RemoveServiceFromServer(CLIENT *client, op_num_service *rmv_svc,
			     char **reply);

void MakeFileType(char *pathname, char *filename, file_t *out);

static char *_RemoveExtensionSO(char *so_filename);

int main(int argc, char *argv[])
{
    CLIENT *client;
    struct timeval pertry_timeout;
    enum clnt_stat clnt_stat;
    
    if(argc <= 2) {
	PrintUsage(argv[0]);
	exit(1);
    }
    
    pertry_timeout.tv_sec = 200;
    pertry_timeout.tv_usec = 0;
   
    if(argc == 10 && argv[1][0] == 'a') {
// argv: 0    1    2         3      4      5       6        7        8          9
//     client a <server> <svc num> <so> <descr> <so in> <desc in> <so out> <descr out>
	op_service add_svc;
	univ_svr_reply reply = { NULL, 0, 0, 0 };
	file_t so;	
	int upload_success;

	client = ConnectClientRPC(argv[2]);

	printf("Get Password: ");
	add_svc.password = GetStringAndAllocate(stdin);

	if(!(add_svc.svc = (service *) malloc(sizeof(service)))) {
	    fprintf(stderr, "malloc error\n");
	    exit(0);
	}
	
	add_svc.svc->descr = argv[5];
	add_svc.svc->number = atol(argv[3]);
	add_svc.svc->funcname = _RemoveExtensionSO(argv[4]);
	add_svc.svc->arg_in = argv[7];
	add_svc.svc->so_in = argv[6];
	add_svc.svc->arg_out = argv[9];
	add_svc.svc->so_out = argv[8];

	if((clnt_stat = clnt_call(client, ADD_SERVICE,
				  (xdrproc_t) xdr_op_service, (char *) &add_svc,
				  (xdrproc_t) xdr_univ_svr_reply, (char *) &reply,
				  pertry_timeout)) != RPC_SUCCESS) {
	    clnt_perror(client, "rpc");
	    exit(-1);	    
	}

	printf("%s\n", reply.msg);

	upload_success = 1;
	if(reply.download_so_func) {
	    char so_filename[MAXNAME];
	    sprintf(so_filename, "%s.so", add_svc.svc->funcname);
	    
	    upload_success = UploadFileToServer(client, 
						 CLIENT_SO_PROC_DIR, 
						 so_filename,
						 add_svc.svc->number, 
						 add_svc.password, 1);
	    
	}
	
	if(upload_success && reply.download_so_in)
	    upload_success = UploadFileToServer(client, CLIENT_SO_DIR, 
						add_svc.svc->so_in,
						add_svc.svc->number, 
						add_svc.password, 0);

	if(upload_success && reply.download_so_out)
	    upload_success = UploadFileToServer(client, CLIENT_SO_DIR, 
						add_svc.svc->so_out,
						add_svc.svc->number, 
						add_svc.password, 0);

	if(!upload_success) {
	    char *reply = NULL;
	    op_num_service rmv_svc;
	    
	    rmv_svc.password = add_svc.password;
	    rmv_svc.num_svc  = add_svc.svc->number;
	    
	    RemoveServiceFromServer(client, &rmv_svc, &reply);
	    printf("%s\n", reply);
	}

	free(add_svc.password);
	free(add_svc.svc->funcname);
	free(reply.msg);

    } else if(argc == 4 && argv[1][0] == 'r') {
// argv: 0    1    2             3
//     client r <server> <number of service>
	op_num_service rmv_svc;
	char *reply = NULL;	

	client = ConnectClientRPC(argv[2]);

	printf("Get Password: ");
	rmv_svc.password = GetStringAndAllocate(stdin);
	rmv_svc.num_svc = atol(argv[3]);

	RemoveServiceFromServer(client, &rmv_svc, &reply);

	printf("%s\n", reply);

	free(rmv_svc.password);
	free(reply);
    } else if(argc == 3 && argv[1][0] == 'c') {
// argv: 0    1    2
//     client c <server>
	passwords pp;
	char *reply = NULL;	

	client = ConnectClientRPC(argv[2]);

	printf("Get old password: ");
	pp.old_password = GetStringAndAllocate(stdin);
	printf("Get new password: ");
	pp.new_password = GetStringAndAllocate(stdin);

	if((clnt_stat = clnt_call(client, CHANGE_PASSWD,
				  (xdrproc_t) xdr_passwords, (char *) &pp,
				  (xdrproc_t) xdr_wrapstring, (char *) &reply,
				  pertry_timeout)) != RPC_SUCCESS) {
	    clnt_perror(client, "rpc");
	    exit(-1);	    
	}

	printf("%s\n", reply);

	free(pp.old_password);
	free(pp.new_password);
	free(reply);
    } else if(argc == 3 && argv[1][0] == 'l') {
// argv: 0    1    2
//     client l <server>
	list listsvc;
	char buffer[BUFFERSIZE];
	u_long n_svc;
	service *chosen_svc;
	so_type *input_type, *output_type;
	char *ptr_in, *ptr_out;

	client = ConnectClientRPC(argv[2]);

	InitList(&listsvc, sizeof(service),
		 DestroyService, (xdrproc_t) xdr_service);
	
	if((clnt_stat = clnt_call(client, LIST_SERVICES,
				  (xdrproc_t) xdr_void, 0,
				  (xdrproc_t) xdr_list, (char *) &listsvc,
				  pertry_timeout)) != RPC_SUCCESS) {
	    clnt_perror(client, "rpc");
	    exit(-1);
	}
	    
	PrintListServices(&listsvc);
	printf("Choose a service (number): ");
	n_svc = atol(fgets(buffer, BUFFERSIZE, stdin));

	if( (chosen_svc = SearchService(&listsvc, n_svc)) == NULL) {
	    fprintf(stderr, "Service not present\n");
	    exit(0);
	}
	
	if(!CheckFileSO(CLIENT_SO_DIR, chosen_svc->so_in))
	    GetSharedObjectFromServer(client, chosen_svc->so_in);

	if(!CheckFileSO(CLIENT_SO_DIR, chosen_svc->so_out))
	    GetSharedObjectFromServer(client, chosen_svc->so_out);
	
	input_type  = MakeSharedObjectType(CLIENT_SO_DIR, chosen_svc->so_in);
	output_type = MakeSharedObjectType(CLIENT_SO_DIR, chosen_svc->so_out);
	
	ptr_in = (*(input_type->new))();
	printf("Get Input:\n");
	(*(input_type->scan))(stdin, ptr_in);
	printf("input: "); 
	(*(input_type->print))(stdout, ptr_in); 
	printf("\n");

	ptr_out = (*(output_type->new))();
	
	if((clnt_stat = clnt_call(client, n_svc,
			      input_type->filter, ptr_in,
			      output_type->filter, ptr_out,
			      pertry_timeout)) != RPC_SUCCESS) {
	    clnt_perror(client, "rpc");
	    exit(-1);
	}
	
	printf("Result:\n"); 
	(*(output_type->print))(stdout, ptr_out); 
	printf("\n");

	(*(input_type->destroy))(ptr_in);
	(*(output_type->destroy))(ptr_out);
    } else {
	PrintUsage(argv[0]);
	exit(1);
    }
}

void PrintUsage(char *name_exe)
{
    printf("\nUniversal Client\n");
    printf("Usage:\n");
    printf("%s l <server address>\n", name_exe);
    printf("%s a <server address> <svc num> <so> <descr> <so in> <descr in> <so out> <descr out>\n", name_exe);
    printf("%s r <server address> <svc num>\n", name_exe);
    printf("%s c <server address>\n\n", name_exe);
}

CLIENT *ConnectClientRPC(char *server_name)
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

void PrintListServices(list *listsvc)
{ 
    service *svc;

    for_each_obj_in_list(svc, *listsvc) 
	PrintService(svc);
}

char *GetStringAndAllocate(FILE *fp)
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

void GetSharedObjectFromServer(CLIENT *client, char *so_filename)
{
    file_t out = { 0, NULL };
    char so[MAXNAME];
    int fd;    
    enum clnt_stat clnt_stat;
    struct timeval pertry_timeout;
    
    pertry_timeout.tv_sec = 200;
    pertry_timeout.tv_usec = 0;
   
    printf("Request downloading for %s...\n", so_filename);

    if((clnt_stat = clnt_call(client, GET_SO,
			      (xdrproc_t) xdr_wrapstring, (char *) &so_filename,
			      (xdrproc_t) xdr_file_t, (char *) &out,
			      pertry_timeout)) != RPC_SUCCESS) {
	clnt_perror(client, "rpc");
	exit(-1);
    }
    
    sprintf(so, "%s%s", CLIENT_SO_DIR, so_filename);
    if((fd = open(so, O_CREAT | O_WRONLY, 0755)) == -1) {
	fprintf(stderr, "open error %s in GetSharedObjectFromServer\n", so);
	perror("");
	exit(1);
    }
    if(write(fd, out.content, out.size) != out.size) {
	fprintf(stderr, "write error in GetSharedObjectFromServer\n");
	exit(1);
    }

    free(out.content);
    close(fd);

    printf("Download %s complete!\n", so_filename);
}

int UploadFileToServer(CLIENT *client, 
		       char *so_pathname, char *so_filename, 
		       u_long svc_ref, char *password,
		       int is_a_proc)
{
    post_file_so_t so;
    int result;
    enum clnt_stat clnt_stat;
    struct timeval pertry_timeout;
    
    pertry_timeout.tv_sec = 200;
    pertry_timeout.tv_usec = 0;

    GetFile(so_pathname, so_filename, &so.file_so);
    so.password = password;
    so.svc_num_ref = svc_ref;
    so.filename = so_filename;
    so.is_a_proc = is_a_proc;

    if((clnt_stat = clnt_call(client, POST_SO,
			      (xdrproc_t) xdr_post_file_so_t,
			      (char *) &so,
			      (xdrproc_t) xdr_int, 
			      (char *) &result,
				      pertry_timeout)) != RPC_SUCCESS) {
	clnt_perror(client, "rpc");
	exit(-1);	    
    }

    free(so.file_so.content);

    return result;
}

void RemoveServiceFromServer(CLIENT *client, op_num_service *rmv_svc,
			     char **reply)
{
    enum clnt_stat clnt_stat;
    struct timeval pertry_timeout;
    
    pertry_timeout.tv_sec = 200;
    pertry_timeout.tv_usec = 0;
    
    if((clnt_stat = clnt_call(client, REMOVE_SERVICE,
			      (xdrproc_t) xdr_op_num_service, 
			      (char *) rmv_svc,
			      (xdrproc_t) xdr_wrapstring, (char *) reply,
			      pertry_timeout)) != RPC_SUCCESS) {
	clnt_perror(client, "rpc");
	exit(-1);	    
    }
}

static char *_RemoveExtensionSO(char *so_filename)
{
    int len = strlen(so_filename) - 3;
    char *p = (char *) malloc((len + 1) * sizeof(char));
    int i;

    if(!p) {
	fprintf(stderr, "malloc error in _RemoveExtensionSO\n");
	exit(1);
    }
    
    for(i=0; i<len; i++) 
	p[i] = so_filename[i];
    p[len] = '\0';
    
    return p;
}

