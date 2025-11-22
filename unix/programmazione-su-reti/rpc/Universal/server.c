#include <stdio.h>
#include <fcntl.h>
#include <dlfcn.h>
#include "universal.h"
#include "list.h"
#include "service.h"
#include "univ_cli_ser.h"
#include "server.h"

static char *msg_ok = "Operation completed\n";
static char *msg_err_passwd = "Password incorrect\n";
static char *msg_already_present = "Service already present\n";
static char *msg_not_present = "Service not present\n";
static char *msg_upload_ok = "Upload complete\n";
static char *msg_upload_fail = "Upload failed\n";
static char *msg_request_upload = "Request upload\n";

int dispatch(struct svc_req *req, SVCXPRT *transp);

static list listsvc;
static char *passwd;

static int GetSharedObjectFromClient(SVCXPRT *transp, char *pathname,
				     char *filename);

static char *_CallProcedureInSharedObject(char *in, char *procname);

static int _RemoveServiceByNumber(u_long num_svc);

static void _init_password(void);
static void _add_init_services(void);
static char *_allocate_string(char *str);

int main(void)
{
    SVCXPRT *transp;

    if (!(transp = svctcp_create(RPC_ANYSOCK, 0 , 0))) {
	fprintf(stderr,"Non posso creare il servizio\n");
	exit(-1);
    }
    
    pmap_unset(UNIV_PROG, UNIV_VERS);
    
    if (!svc_register(transp, UNIV_PROG, UNIV_VERS,
		      (void *) dispatch, IPPROTO_TCP)){
	fprintf(stderr, "Non posso registrare il servizio\n");
	exit (1);
    }
    
    InitList(&listsvc, sizeof(service), 
	    DestroyService, (xdrproc_t) xdr_service);

    _init_password();
    _add_init_services();

    svc_run();    
}

int dispatch(struct svc_req *req, SVCXPRT *transp)
{
    switch (req->rq_proc) {
	
        case NULLPROC:
	    if (!svc_sendreply(transp, (xdrproc_t) xdr_void, NULL)) {
		fprintf(stderr, "Error in NULLPROC\n");
		return (1);
	    }
	    break;

        case LIST_SERVICES:
	{
	    if (!svc_sendreply(transp, 
			       (xdrproc_t) xdr_list, (char *) &listsvc)) {
		fprintf(stderr, "Error in LIST_SERVICES\n");
		return (3);
	    }
	    return(1);
	}        
	
	case ADD_SERVICE:
	{
	    op_service add_svc;
	    univ_svr_reply reply = { NULL, 0, 0, 0 };
	    char so_filename[MAXNAME];
	    
	    add_svc.password = NULL;
	    add_svc.svc = NewService();
	    
	    if(!svc_getargs(transp, (xdrproc_t) xdr_op_service, 
			    (char *) &add_svc)) {
		fprintf(stderr, "Error receving arguments in ADD_SERVICE\n");
		DestroyService(add_svc.svc);
		return (4);
	    }
	    
	    if(strcmp(add_svc.password, passwd) != 0) {
		DestroyService(add_svc.svc);
		free(add_svc.password);
		reply.msg = msg_err_passwd;
		if(!svc_sendreply(transp, 
				  (xdrproc_t) xdr_univ_svr_reply, 
				  (char *) &reply)) {
		    fprintf(stderr, "Error sending reply in ADD_SERVICE\n");
		    return (5);
		}
		return (6);
	    }
	    free(add_svc.password);

	    if(SearchService(&listsvc, add_svc.svc->number)) {
		DestroyService(add_svc.svc);
		reply.msg = msg_already_present;
		if(!svc_sendreply(transp, 
				  (xdrproc_t) xdr_univ_svr_reply,
				  (char *) &reply)) {
		    fprintf(stderr, "Error sending reply in ADD_SERVICE\n");
		    return (5);
		}
		return (6);
	    }

	    sprintf(so_filename, "%s.so", add_svc.svc->funcname);
	    reply.msg = msg_ok;

	    if(!CheckFileSO(SERVER_SO_PROC_DIR, so_filename)) {
		reply.download_so_func = 1;
		reply.msg = msg_request_upload;
	    }

	    if(!CheckFileSO(SERVER_SO_DIR, add_svc.svc->so_in)) {
		reply.download_so_in = 1;
		reply.msg = msg_request_upload;
	    }

	    if(!CheckFileSO(SERVER_SO_DIR, add_svc.svc->so_out)) {
		reply.download_so_out = 1;
		reply.msg = msg_request_upload;
	    }

	    if(!svc_sendreply(transp, 
			      (xdrproc_t) xdr_univ_svr_reply, 
			      (char *) &reply)) {
		fprintf(stderr, "Error in ADD_SERVICE\n");
		return (5);
	    }

	    if(reply.download_so_func &&
	       !GetSharedObjectFromClient(transp, SERVER_SO_PROC_DIR,
					  so_filename)) {
		DestroyService(add_svc.svc);
		return (6);
	    }

	    if(reply.download_so_in &&
	       !GetSharedObjectFromClient(transp, SERVER_SO_DIR,
					  add_svc.svc->so_in)) {
		DestroyService(add_svc.svc);
		return (6);
	    }

	    if(reply.download_so_out &&
	       !GetSharedObjectFromClient(transp, SERVER_SO_DIR,
					  add_svc.svc->so_out)) {
		DestroyService(add_svc.svc);
		return (6);
	    }

	    InsertNode(&listsvc, MakeNodeFromObj(add_svc.svc));
	    
	    break;
	}
	
	case REMOVE_SERVICE:
	{
	    op_num_service rmv_svc;
	    char *reply;
	    
	    rmv_svc.password = NULL;
	    
	    if(!svc_getargs(transp, (xdrproc_t) xdr_op_num_service, 
			    (char *) &rmv_svc)) {
		fprintf(stderr, "Error receving arguments in REMOVE_SERVICE\n");
		return (4);
	    }

	    if(strcmp(rmv_svc.password, passwd) != 0) {
		free(rmv_svc.password);
		reply = msg_err_passwd;
		if(!svc_sendreply(transp, 
				  (xdrproc_t) xdr_wrapstring, (char *) &reply)) {
		    fprintf(stderr, "Error sending reply in REMOVE_SERVICE\n");
		    return (5);
		}
		return (6);
	    }
	    
	    if(!_RemoveServiceByNumber(rmv_svc.num_svc))
		reply = msg_not_present;
	    else
		reply = msg_ok;
	    
	    free(rmv_svc.password);
	    if(!svc_sendreply(transp, 
			      (xdrproc_t) xdr_wrapstring, (char *) &reply)) {
		fprintf(stderr, "Error sending reply in REMOVE_SERVICE\n");
		return (5);
	    }
	    break;
	}

	case CHANGE_PASSWD:
	{
	    passwords pp;
	    char *reply;
	    
	    pp.old_password = pp.new_password = NULL;
	    
	    if(!svc_getargs(transp, (xdrproc_t) xdr_passwords, 
			    (char *) &pp)) {
		fprintf(stderr, "Error receving arguments in CHANGE_PASSWD\n");
		return (4);
	    }

	    if(strcmp(pp.old_password, passwd) != 0) {
		free(pp.new_password);
		reply = msg_err_passwd;
	    } else {
		free(passwd);
		passwd = pp.new_password;
		reply = msg_ok;
	    }

	    free(pp.old_password);

	    if(!svc_sendreply(transp, (xdrproc_t) xdr_wrapstring, (char *) &reply)) {
		fprintf(stderr, "Error sending reply in REMOVE_SERVICE\n");
		return (5);
	    }
	    
	    break;
	}

	case GET_SO:
	{
	    file_t so;
	    char *file_so = NULL;

	    if(!svc_getargs(transp, (xdrproc_t) xdr_wrapstring, 
			    (char *) &file_so)) {
		fprintf(stderr, "Error receving arguments in GET_SO\n");
		return (4);
	    }

	    GetFile(SERVER_SO_DIR, file_so, &so);
	    
	    if(!svc_sendreply(transp, (xdrproc_t) xdr_file_t, (char *) &so)) {
		fprintf(stderr, "Error sending reply in GET_SO\n");
		return (5);
	    }
	    
	    free(file_so);
	    free(so.content);
	    
	    break;
	}

	case POST_SO:
	{
	    post_file_so_t so;
	    int result = 0;
	    int fd;
	    char filename[MAXNAME];

	    bzero(&so, sizeof(so));
	    if(!svc_getargs(transp, (xdrproc_t) xdr_post_file_so_t, 
			    (char *) &so)) {
		fprintf(stderr, "Error receving arguments in POST_SO\n");
		return (1);
	    }

	    if(strcmp(so.password, passwd) != 0) {
		result = 0;
	    } else {		
		if(so.is_a_proc) 
		    sprintf(filename, "%s%s", SERVER_SO_PROC_DIR, so.filename);
		else
		    sprintf(filename, "%s%s", SERVER_SO_DIR, so.filename);
		
		if((fd = open(filename, O_CREAT | O_WRONLY, 0755)) == -1) {
		    fprintf(stderr, "open error %s in POST_SO\n", so);
		    perror("");
		    result = 0;
		} else {		    
		    if(write(fd, so.file_so.content, so.file_so.size) != 
		       so.file_so.size) {
			fprintf(stderr, "write error in POST_SO\n");
			result = 0;
		    } else result = 1;
		    close(fd);
		}
	    }

	    free(so.file_so.content);
	    free(so.password);
	    free(so.filename);
	    
	    if(!svc_sendreply(transp, (xdrproc_t) xdr_int, (char *) &result)) {
		fprintf(stderr, "Error sending reply in GET_SO\n");
		return (1);
	    }
	    
	    if(!result) return (1);
	    
	    break;
	}

        default:
	{
	    service *req_svc;
	    so_type *shared_obj_in, *shared_obj_out;
	    char *in, *out;
	    void *shared_obj_proc;
	    
	    
	    if(!(req_svc = SearchService(&listsvc, req->rq_proc))) {
		if(!svc_sendreply(transp, (xdrproc_t) xdr_void, NULL)) {
		    fprintf(stderr, "Error sending reply\n");
		    return (7);
		}
		dprintf("Service %ld not in list\n", req->rq_proc);
		return (8);
	    }
	    
	    shared_obj_in  = MakeSharedObjectType(SERVER_SO_DIR, req_svc->so_in);
	    shared_obj_out = MakeSharedObjectType(SERVER_SO_DIR, req_svc->so_out);

	    in  = (*(shared_obj_in->new))();

	    if(!svc_getargs(transp, shared_obj_in->filter, in)) {
		fprintf(stderr, "Error receving arguments for %s\n", req_svc->funcname);
		(*(shared_obj_in->destroy))(in);
		return (8);
	    }
	    
	    out = _CallProcedureInSharedObject(in, req_svc->funcname);

	    if(!svc_sendreply(transp, shared_obj_out->filter, out)) {
		fprintf(stderr, "Error sending reply for %s\n", req_svc->funcname);
		return (7);
	    }

	    (*(shared_obj_in->destroy))(in);
	    (*(shared_obj_out->destroy))(out);

	    dlclose(shared_obj_in->handle);
	    dlclose(shared_obj_out->handle);
	}
    }
    return 0;
}

static int GetSharedObjectFromClient(SVCXPRT *transp, char *pathname,
				     char *filename)
{
    file_t in = { 0, NULL };
    char so[MAXNAME];
    int fd;

    printf("Request downloading for %s...\n", filename);

    if(!svc_getargs(transp, (xdrproc_t) xdr_file_t, (char *) &in)) {
	fprintf(stderr, "Error receving arguments for GetSharedObjectFromClient\n");
	return 0;
    }

    sprintf(so, "%s%s", pathname, filename);
    if((fd = open(so, O_CREAT | O_WRONLY, 0755)) == -1) {
        fprintf(stderr, "open error %s in GetSharedObjectFromClient\n", so);
        perror("");
	free(in.content);
	if (!svc_sendreply(transp, (xdrproc_t) xdr_wrapstring, 
			   (char *) &msg_upload_fail)) {
	    fprintf(stderr, 
		    "Error sending reply in GetSharedObjectFromClient\n");
	    return 0;
	}
        return 0;
    }
    if(write(fd, in.content, in.size) != in.size) {
        fprintf(stderr, "write error in GetSharedObjectFromClient\n");
        perror("");
	free(in.content);
	close(fd);
	if (!svc_sendreply(transp, (xdrproc_t) xdr_wrapstring, 
			   (char *) &msg_upload_fail)) {
	    fprintf(stderr, 
		    "Error sending reply in GetSharedObjectFromClient\n");
	    return 0;
	}
        return 0;
    }

    free(in.content);
    close(fd);

    if (!svc_sendreply(transp, (xdrproc_t) xdr_wrapstring, 
		       (char *) &msg_upload_ok)) {
	fprintf(stderr, "Error sending reply in GetSharedObjectFromClient\n");
	return 0;
    }

    printf("Download %s complete!\n", filename);    

    return 1;
}

static char *_CallProcedureInSharedObject(char *in, char *procname)
{
    void *handle;
    char *error;
    char so[MAXNAME];
    char *(*func)(char *);
    char *out;

    strcpy(so, SERVER_SO_PROC_DIR);
    strcat(so, procname);
    strcat(so, ".so");

    if(!(handle = dlopen(so, RTLD_LAZY))) {
        fprintf(stderr, "Cannot open shared library for procedure %s\n",
                procname);
        fputs(dlerror(), stderr);
        exit(1);
    }

    func = dlsym(handle, procname);
    if ((error = dlerror()) != NULL)  {
        fprintf (stderr, "procname %s\n", error);
        exit(1);
    }

    out = (*func)(in);

    dlclose(handle);

    return out;
}

static int _RemoveServiceByNumber(u_long num_svc)
{
    node_pointer prev, curr;
    service *curr_svc;

    prev = FirstNode(&listsvc);
    for_each_node_in_list(curr, listsvc) {
	curr_svc = GetObjOfNode(curr);
	if(curr_svc->number == num_svc) break;
	prev = curr;
    }

    if(!curr) return 0;

    DeleteNode(&listsvc, prev, curr);

    return 1;
}

static void _init_password(void)
{
    if(!(passwd = (char *) malloc((strlen("pippo") + 1) * sizeof(char)))) {
	fprintf(stderr, "malloc error in _init_password\n");
	exit(1);
    }
    strcpy(passwd, "pippo");
}

static void _add_init_services(void)
{
    service *svc;

    // aggiunge il servizio ADD_SERVICE alla lista
    if(!(svc = (service *) malloc(sizeof(service)))) {
	fprintf(stderr, "malloc error in _add_init_services\n");
	exit(1);
    }    
    svc->descr = _allocate_string("Add service to server");
    svc->number = ADD_SERVICE;
    svc->funcname = _allocate_string("add_services");
    svc->arg_in = _allocate_string("op_service");
    svc->so_in = _allocate_string("d_op_service.so");
    svc->arg_out = _allocate_string("d_string");
    svc->so_out = _allocate_string("d_string.so");
    InsertNode(&listsvc, MakeNodeFromObj(svc));
/*
    // aggiunge il servizio "converti euro in lire" alla lista
    if(!(svc = (service *) malloc(sizeof(service)))) {
	fprintf(stderr, "malloc error in _add_init_services\n");
	exit(1);
    }    
    svc->descr = _allocate_string("Conversione euro in lire");
    svc->number = 10;
    svc->funcname = _allocate_string("euro_in_lire");
    svc->arg_in = _allocate_string("double");
    svc->so_in = _allocate_string("d_double.so");
    svc->arg_out = _allocate_string("long");
    svc->so_out = _allocate_string("d_long.so");
    InsertNode(&listsvc, MakeNodeFromObj(svc));
*/
}

static char *_allocate_string(char *str)
{
    char *p = (char *) malloc((strlen(str) + 1) * sizeof(char));
    if(!p) {
	fprintf(stderr, "malloc error in _allocate_string\n");
	exit(1);
    }
    strcpy(p, str);
    return p;
}



