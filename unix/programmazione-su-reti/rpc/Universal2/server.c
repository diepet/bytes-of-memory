#include <stdio.h>
#include <fcntl.h>
#include <dlfcn.h>
#include <rpc/rpc.h>
#include "universal.h"
#include "server.h"

static char *msg_ok = "Operation completed\n";
static char *msg_err_passwd = "Password incorrect\n";
static char *msg_upload_svcs_fail = "Upload of services failed\n";
static char *msg_already_present = "Service %ld already present\n";
static char *msg_not_present = "Service not present\n";
static char *msg_file_not_present = "File %s not present\n";
static char *msg_upload_ok = "Upload %s complete";
static char *msg_upload_fail = "Upload %s failed\n";
static char *msg_request_upload = "Request upload: ";

int dispatch(struct svc_req *req, SVCXPRT *transp);

static list list_so;
static char *passwd;

static void _init_password(void);
static void _add_init_services(void);

static int _WriteFileOnDisk(file_t *so, char *so_name);
static u_long _CheckPresenceOfServices(list *list_svc);
static void _CreateEmptyFile(char *filename);
static int _GetSharedObjectFromClient(SVCXPRT *transp, char *pathname,
				      char *filename);

static char *_CallProcedureInSharedObject(char *in, shared_obj_t *so,
					  service_t *svc);

static int _RemoveServiceByNumber(u_long svc_to_remove, int remove_all);

service_t *_SearchService(list *all_svcs, u_long svc_searched,
			  shared_obj_t **so);

static char *_allocate_string(char *str);

#ifdef DEBUG
static void _PrintListServices(list *all_svcs);
#endif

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
    
    InitList(&list_so, sizeof(shared_obj_t), (new_proc_t) NewSharedObjType,
	    DestroySharedObjType, (xdrproc_t) xdr_shared_obj_t);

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
#ifdef DEBUG
	    _PrintListServices(&list_so);
#endif
	    if (!svc_sendreply(transp, 
			       (xdrproc_t) xdr_list, (char *) &list_so)) {
		fprintf(stderr, "Error in LIST_SERVICES\n");
		return (1);
	    }
	    break;
	}        
	
	case ADD_SERVICES:
	{
	    add_services_t add_svcs;
	    add_reply_t reply;
	    u_long svc_present;
	    char **so_to_download;
	    service_t *svc;
	    shared_obj_t *new_so;
	    
	    InitAddServicesType(&add_svcs);
	    InitReply(&reply);

	    if(!svc_getargs(transp, (xdrproc_t) xdr_add_services_t, 
			    (char *) &add_svcs)) {
		fprintf(stderr, "Error receving arguments in ADD_SERVICES\n");
		return (1);
	    }
	    
	    if(strcmp(add_svcs.password, passwd) != 0) {
		DestroyAddServicesType(&add_svcs);
		reply.msg = msg_err_passwd;
		if(!svc_sendreply(transp, 
				  (xdrproc_t) xdr_add_reply_t,
				  (char *) &reply)) {
		    fprintf(stderr, "Error sending reply in ADD_SERVICES\n");
		    return (1);
		}
		return (1);
	    }

	    if(!_WriteFileOnDisk(&add_svcs.so, add_svcs.so_filename)) {
		DestroyAddServicesType(&add_svcs);
		reply.msg = msg_upload_svcs_fail;
		if(!svc_sendreply(transp, 
				  (xdrproc_t) xdr_add_reply_t,
				  (char *) &reply)) {
		    fprintf(stderr, "Error sending reply in ADD_SERVICES\n");
		    return (1);
		}
		return (1);

	    }

	    free(add_svcs.password);
	    free(add_svcs.so.content);
	    new_so = NewSharedObjType();	    
	    MakeSharedObjTypeFromFile(new_so, SERVER_SO_DIR, 
				      add_svcs.so_filename);

	    if((svc_present = _CheckPresenceOfServices(&new_so->list_svc)) 
	       > 0) {
		char msg_buffer[MAXMSGREPLY];
		char filename[MAXFILENAME];

		sprintf(filename, "%s%s", SERVER_SO_DIR, add_svcs.so_filename);
		free(add_svcs.so_filename);
		unlink(filename);
		DestroySharedObjType(new_so);

		sprintf(msg_buffer, msg_already_present, svc_present);
		reply.msg = msg_buffer;
		if(!svc_sendreply(transp, 
				  (xdrproc_t) xdr_add_reply_t,
				  (char *) &reply)) {
		    fprintf(stderr, "Error sending reply in ADD_SERVICES\n");
		    return (1);
		}
		return (1);
	    }

	    reply.msg = msg_ok;
	    for_each_obj_in_list(svc, new_so->list_svc) {
		if(!FileExists(SERVER_SO_DIR, svc->so_in)) {
		    AddMissingSo(&reply, svc->so_in);
		    reply.msg = msg_request_upload;
		    _CreateEmptyFile(svc->so_in);
		}

		if(!FileExists(SERVER_SO_DIR, svc->so_out)) {
		    AddMissingSo(&reply, svc->so_out);
		    reply.msg = msg_request_upload;
		    _CreateEmptyFile(svc->so_out);
		}
	    }

#ifdef DEBUG
	    PrintAddReply(&reply);
#endif

	    if(!svc_sendreply(transp, 
			      (xdrproc_t) xdr_add_reply_t,
			      (char *) &reply)) {
		char filename[MAXFILENAME];

		sprintf(filename, "%s%s", SERVER_SO_DIR, add_svcs.so_filename);
		free(add_svcs.so_filename);
		unlink(filename);
		DestroySharedObjType(new_so);
		DestroyList(&reply.missing_so);

		fprintf(stderr, "Error in ADD_SERVICE\n");
		return (1);
	    }

	    for_each_obj_in_list(so_to_download, reply.missing_so) {
	       	if(!_GetSharedObjectFromClient(transp, SERVER_SO_DIR,
					       *so_to_download)) {
		    char filename[MAXFILENAME];
		    
		    sprintf(filename, "%s%s", SERVER_SO_DIR, 
			    add_svcs.so_filename);
		    free(add_svcs.so_filename);
		    unlink(filename);
		    DestroySharedObjType(new_so);
		    DestroyList(&reply.missing_so);
		    return (1);
		}

	    }
	    DestroyList(&reply.missing_so);

	    InsertNode(&list_so, MakeNodeFromObj(new_so));

#ifdef DEBUG
	    _PrintListServices(&list_so);
#endif
	    break;
	}
	
	case REMOVE_SERVICE:
	{
	    rmv_services_t rmv;
	    char *reply;

	    InitRemoveServices(&rmv);

	    if(!svc_getargs(transp, (xdrproc_t) xdr_rmv_services_t,
			    (char *) &rmv)) {
		fprintf(stderr, "Error receving arguments in REMOVE_SERVICE\n");
		return (1);
	    }
	    
	    if(strcmp(rmv.password, passwd) != 0) {
		free(rmv.password);
		reply = msg_err_passwd;
		if(!svc_sendreply(transp,(xdrproc_t) xdr_wrapstring,
				  (char *) &reply)) {
		    fprintf(stderr, "Error sending reply in REMOVE_SERVICE\n");
		    return (1);
		}
		return (1);
	    }

	    free(rmv.password);

	    if(!_RemoveServiceByNumber(rmv.svc, rmv.remove_all))
		reply = msg_not_present;
	    else
		reply = msg_ok;
	    
	    if(!svc_sendreply(transp, 
			      (xdrproc_t) xdr_wrapstring, (char *) &reply)) {
		fprintf(stderr, "Error sending reply in REMOVE_SERVICE\n");
		return (1);
	    }
	    break;
	}
	
	case CHANGE_PASSWD:
	{
	    passwords_t pp;
	    char *reply;
	    
	    pp.old_password = pp.new_password = NULL;
	    
	    if(!svc_getargs(transp, (xdrproc_t) xdr_passwords_t, 
			    (char *) &pp)) {
		fprintf(stderr, "Error receving arguments in CHANGE_PASSWD\n");
		return (4);
	    }

	    if(strcmp(pp.old_password, passwd) != 0) {
		free(pp.new_password);
		reply = msg_err_passwd;
	    } else {
		FILE *fp;
		if((fp = fopen(SERVER_PWD, "wb")) == NULL) {
		    fprintf(stderr, "open error %s\n", SERVER_PWD);
		    perror("");
		    exit(1);
		}
		fprintf(fp, "%s\n", pp.new_password);
		fclose(fp);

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
	    char *so_requested = NULL;
	    get_reply_t reply;
	    char msg_buffer[MAXMSGREPLY];

	    if(!svc_getargs(transp, (xdrproc_t) xdr_wrapstring, 
			    (char *) &so_requested)) {
		fprintf(stderr, "Error receving arguments in GET_SO\n");
		return (1);
	    }

	    if(MakeFileType(SERVER_SO_DIR, so_requested, &reply.so))
		reply.msg = msg_ok;
	    else {
		sprintf(msg_buffer, msg_file_not_present, so_requested);
		reply.msg = msg_buffer;
		reply.so.size = 0;
	    }

	    if(!svc_sendreply(transp, (xdrproc_t) xdr_get_reply_t, 
			      (char *) &reply)) {
		fprintf(stderr, "Error sending reply in GET_SO\n");
		return (1);
	    }
	    
	    if(reply.so.size > 0) free(reply.so.content);

	    break;
	}

	case SEND_SO:
	{
	    send_so_t so_received;
	    send_so_reply_t reply = { NULL, 0 };
	    int fd;
	    char filename[MAXFILENAME];
	    char msg_buffer[MAXMSGREPLY];

	    InitSendSoType(&so_received);

	    if(!svc_getargs(transp, (xdrproc_t) xdr_send_so_t, 
			    (char *) &so_received)) {
		fprintf(stderr, "Error receving arguments in SEND_SO\n");
		return (1);
	    }

	    if(strcmp(so_received.password, passwd) != 0) {
		reply.msg = msg_err_passwd;
	    } else {		
		sprintf(filename, "%s%s", SERVER_SO_DIR, so_received.filename);
		
		if((fd = open(filename, O_CREAT | O_WRONLY, 0755)) == -1) {
		    fprintf(stderr, "open error %s in SEND_SO\n", 
			    so_received.filename);
		    perror("");
		    sprintf(msg_buffer, msg_upload_fail, 
			    so_received.filename);
		    reply.msg = msg_buffer;
		} else {		    
		    if(write(fd, so_received.so.content, 
			     so_received.so.size) != so_received.so.size) {
			fprintf(stderr, "write error in SEND_SO\n");
			sprintf(msg_buffer, msg_upload_fail, 
				so_received.filename);
			reply.msg = msg_buffer;
		    } else {
			sprintf(msg_buffer, msg_upload_ok, 
				so_received.filename);
			reply.msg = msg_buffer;
			reply.result = 1;
		    }
		    close(fd);
		}
	    }

	    free(so_received.so.content);
	    free(so_received.password);
	    free(so_received.filename);
	    
	    if(!svc_sendreply(transp, (xdrproc_t) xdr_send_so_reply_t,
			      (char *) &reply)) {
		fprintf(stderr, "Error sending reply in SEND_SO\n");
		return (1);
	    }
	    
	    if(!reply.result) return (1);

	    break;
	}

        default:
	{
	    service_t *svc_req;
	    shared_obj_t *so;
	    d_type *so_in, *so_out;
	    char *in, *out;
	    
	    if(!(svc_req = _SearchService(&list_so, req->rq_proc, &so))) {
		if(!svc_sendreply(transp, (xdrproc_t) xdr_void, NULL)) {
		    fprintf(stderr, "Error sending reply\n");
		    return (1);
		}
		dprintf("Service %ld not in list\n", req->rq_proc);
		return (1);
	    }
	    
	    so_in  = MakeDynamicType(SERVER_SO_DIR, svc_req->so_in);
	    so_out = MakeDynamicType(SERVER_SO_DIR, svc_req->so_out);

	    in  = (*(so_in->new))();

	    if(!svc_getargs(transp, so_in->filter, in)) {
		fprintf(stderr, "Error receving arguments for %s\n", 
			svc_req->funcname);
		(*(so_in->destroy))(in);
		return (1);
	    }
	    
	    out = _CallProcedureInSharedObject(in, so, svc_req);

	    if(!svc_sendreply(transp, so_out->filter, out)) {
		fprintf(stderr, "Error sending reply for %s\n", 
			svc_req->funcname);
		return (1);
	    }

	    (*(so_in->destroy))(in);
	    if(so->is_closable) (*(so_out->destroy))(out);

	    dlclose(so_in->handle);
	    dlclose(so_out->handle);
	}
    }
    return 0;
}

static void _init_password(void)
{
    FILE *fp;
    long len_password;

    if((fp = fopen(SERVER_PWD, "rb")) == NULL) {
	fprintf(stderr, "open error %s\n", SERVER_PWD);
	perror("");
	exit(1);
    }

    len_password = fseek(fp, 0, SEEK_END);
    fseek(fp, 0, SEEK_SET);

    if(!(passwd = (char *) malloc((len_password) * sizeof(char)))) {
	fprintf(stderr, "malloc error in _init_password\n");
	exit(1);
    }
    fscanf(fp, "%s", passwd);
    fclose(fp);
}

static void _add_init_services(void)
{
    FILE *fp;
    char so_filename[MAXFILENAME];
    shared_obj_t *new_so;

    if(fp = fopen(SERVER_INI, "rb")) {
	while(fgets(so_filename, MAXFILENAME, fp)) {
	    so_filename[strlen(so_filename) - 1] = '\0';

	    new_so = NewSharedObjType();	    
	    MakeSharedObjTypeFromFile(new_so, SERVER_SO_DIR, so_filename);
	    InsertNode(&list_so, MakeNodeFromObj(new_so));
	}
	fclose(fp);
    }
}

static int _WriteFileOnDisk(file_t *so, char *so_name)
{
    char filename[MAXFILENAME];
    int fd;

    sprintf(filename, "%s%s", SERVER_SO_DIR, so_name);
    
    if((fd = open(filename, O_CREAT | O_WRONLY, 0755)) == -1) {
	fprintf(stderr, "open error %s\n", filename);
	perror("");
	return 0;
    }

    if(write(fd, so->content, so->size) != so->size) {
	fprintf(stderr, "write error\n");
	return 0;
    }

    close(fd);
    return 1;
}

static u_long _CheckPresenceOfServices(list *list_new_svcs)
{
    node_pointer np, np_new_svc;
    shared_obj_t *curr_so;
    service_t *svc, *curr_new_svc;
    int found = 0;

    for(np = FirstNode(&list_so); np; np = NextNode(np)) {
	
	curr_so = GetObjOfNode(np);
	for_each_obj_in_list(svc, curr_so->list_svc) {
	    for(np_new_svc = FirstNode(list_new_svcs); np_new_svc; 
		np_new_svc = NextNode(np_new_svc)) {
		curr_new_svc = GetObjOfNode(np_new_svc);
		if(curr_new_svc->number == svc->number) return svc->number;
	    }
	}
    }
    return 0;
}

static void _CreateEmptyFile(char *filename)
{
    int fd;
    char pathname[MAXFILENAME];

    sprintf(pathname, "%s%s", SERVER_SO_DIR, filename);

    if((fd = creat(pathname, 0755)) == -1) {
	fprintf(stderr, "creat error file %s\n", filename);
	exit(1);
    }
    close(fd);
}

static int _GetSharedObjectFromClient(SVCXPRT *transp, char *pathname,
				     char *filename)
{
    file_t in = { 0, NULL };
    char so[MAXFILENAME];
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

static char *_CallProcedureInSharedObject(char *in, shared_obj_t *so,
					  service_t *svc)
{
    void *handle;
    char *error;
    char *(*func)(char *);
    char *out;


    if(so->is_closable) {
	char filename[MAXFILENAME];

	sprintf(filename, "%s%s", SERVER_SO_DIR, so->filename);
	if(!(handle = dlopen(filename, RTLD_LAZY))) {
	    fprintf(stderr, "Cannot open shared object %s\n",
		    so->filename);
	    fputs(dlerror(), stderr);
	    exit(1);
	}
    } else handle = so->handle;

    func = dlsym(handle, svc->funcname);
    if ((error = dlerror()) != NULL)  {
	fprintf (stderr, "procname %s\n", error);
	exit(1);
    }	

    out = (*func)(in);

    if(so->is_closable) dlclose(handle);

    return out;
}

static int _RemoveServiceByNumber(u_long svc_to_remove, int remove_all)
{
    node_pointer prev_so, curr_so;
    node_pointer prev_svc, curr_svc;
    shared_obj_t *so;
    service_t *svc;
    int found = 0;

    for(prev_so = curr_so = FirstNode(&list_so); curr_so; 
	curr_so = NextNode(curr_so)) {
	
	so = GetObjOfNode(curr_so);

	prev_svc = FirstNode(&so->list_svc);
	for_each_node_in_list(curr_svc, so->list_svc) {
	    svc = GetObjOfNode(curr_svc);
	    if(svc->number == svc_to_remove) {
		found = 1;
		break;
	    }
	    prev_svc = curr_svc;
	}
	if(found) break;

	prev_so = curr_so;
    }

    if(found && !remove_all) 
	DeleteNode(&so->list_svc, prev_svc, curr_svc);
    
    if((found && remove_all) || (GetNumberObjsIn(&so->list_svc) == 0)) {
	if(!so->is_closable)
	    dlclose(so->handle);
	DeleteNode(&list_so, prev_so, curr_so);
    }

    return found;
}

service_t *_SearchService(list *all_svcs, u_long svc_searched,
			  shared_obj_t **so)
{
    node_pointer np;
    shared_obj_t *curr_so;
    service_t *svc;
    int found = 0;

    for(np = FirstNode(all_svcs); np; np = NextNode(np)) {
	
	curr_so = GetObjOfNode(np);

	for_each_obj_in_list(svc, curr_so->list_svc) {
	    if(svc->number == svc_searched) {
		*so = curr_so;
		return svc;
	    }
	}
    }
    
    return NULL;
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

#ifdef DEBUG
static void _PrintListServices(list *all_svcs)
{ 
    shared_obj_t *so;
    node_pointer np;

    for(np = FirstNode(all_svcs); np; np = NextNode(np)) 
    	PrintSharedObjType(np->obj);
}
#endif
