#include <stdio.h>
#include <fcntl.h>
#include <dlfcn.h>
#include <rpc/rpc.h>
#include "universal.h"

#define FILE_SO_SERVER "counter.so"

int dispatch(struct svc_req *req, SVCXPRT *transp);

static shared_obj_t so_server;

static void _add_init_services(void);

static char *_CallProcedureInSharedObject(char *in, service_t *svc);

service_t *_SearchServiceByNumber(list *list_svcs, u_long svc_searched);

#ifdef DEBUG
void _PrintServices(void);
#endif

int main(void)
{
    SVCXPRT *transp;

    if (!(transp = svctcp_create(RPC_ANYSOCK, 0 , 0))) {
	fprintf(stderr,"Non posso creare il servizio\n");
	exit(-1);
    }
    
    pmap_unset(SERVER_PROG, SERVER_VERS);
    
    if (!svc_register(transp, SERVER_PROG, SERVER_VERS,
		      (void *) dispatch, IPPROTO_TCP)){
	fprintf(stderr, "Non posso registrare il servizio\n");
	exit (1);
    }
    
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
	    _PrintServices();
#endif
	    if (!svc_sendreply(transp, 
			       (xdrproc_t) xdr_list, 
			       (char *) &so_server.list_svc)) {
		fprintf(stderr, "Error in LIST_SERVICES\n");
		return (1);
	    }
	    break;
	}        
	
        default:
	{
	    service_t *svc_req;
	    d_type *so_in, *so_out;
	    char *in, *out;
	    
	    if(!(svc_req = _SearchServiceByNumber(&so_server.list_svc, 
						  req->rq_proc))) {
		if(!svc_sendreply(transp, (xdrproc_t) xdr_void, NULL)) {
		    fprintf(stderr, "Error sending reply\n");
		    return (1);
		}
		dprintf("Service %ld not in list\n", req->rq_proc);
		return (1);
	    }
	    
	    so_in  = MakeDynamicType("./", svc_req->so_in);
	    so_out = MakeDynamicType("./", svc_req->so_out);

	    in  = (*(so_in->new))();

	    if(!svc_getargs(transp, so_in->filter, in)) {
		fprintf(stderr, "Error receving arguments for %s\n", 
			svc_req->funcname);
		(*(so_in->destroy))(in);
		return (1);
	    }
	    
	    out = _CallProcedureInSharedObject(in, svc_req);

	    if(!svc_sendreply(transp, so_out->filter, out)) {
		fprintf(stderr, "Error sending reply for %s\n", 
			svc_req->funcname);
		return (1);
	    }

	    (*(so_in->destroy))(in);

	    dlclose(so_in->handle);
	    dlclose(so_out->handle);
	}
    }
    return 0;
}

static void _add_init_services(void)
{
    InitSharedObjType(&so_server);
    MakeSharedObjTypeFromFile(&so_server, "./", FILE_SO_SERVER);
}

static char *_CallProcedureInSharedObject(char *in, service_t *svc)
{
    char *error;
    char *(*func)(char *);
    char *out;

    func = dlsym(so_server.handle, svc->funcname);
    if ((error = dlerror()) != NULL)  {
	fprintf (stderr, "procname %s\n", error);
	exit(1);
    }	

    out = (*func)(in);

    return out;
}

service_t *_SearchServiceByNumber(list *list_svcs, u_long svc_searched)
{
    service_t *svc;
    
    for_each_obj_in_list(svc, *list_svcs) {
	if(svc->number == svc_searched) break;
    }

    return svc;
}

#ifdef DEBUG
void _PrintServices(void)
{
    service_t *svc;

    for_each_obj_in_list(svc, so_server.list_svc) {
	PrintService(svc);
	printf("\n");
    }
}
#endif
