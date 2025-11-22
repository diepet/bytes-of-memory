#include "universal.h"
#include "service.h"
#include <rpc/rpc.h>

int xdr_op_service(XDR *x, op_service *op_svc)
{
    if(!xdr_wrapstring(x, &op_svc->password))
	return 0;
    
    if(!xdr_service(x, op_svc->svc))
	return 0;
    
    return 1;
}

int xdr_univ_svr_reply(XDR *x, univ_svr_reply *reply)
{
    if(!xdr_wrapstring(x, &reply->msg))
	return 0;

    if(!xdr_int(x, &reply->download_so_func))
	return 0;

    if(!xdr_int(x, &reply->download_so_in))
	return 0;

    if(!xdr_int(x, &reply->download_so_out))
	return 0;

    return 1;
}

int xdr_op_num_service(XDR *x, op_num_service *op_n_svc)
{
    if(!xdr_wrapstring(x, &op_n_svc->password))
	return 0;
    
    if(!xdr_u_long(x, &op_n_svc->num_svc))
	return 0;
    
    return 1;
}

int xdr_passwords(XDR *x, passwords *pp)
{
    if(!xdr_wrapstring(x, &pp->old_password))
	return 0;

    if(!xdr_wrapstring(x, &pp->new_password))
	return 0;

    return 1;
}

int xdr_file_t(XDR *x, file_t *fp)
{
    if(!xdr_u_int(x, &fp->size))
	return 0;

    if(!xdr_bytes(x, &fp->content, &fp->size, 10000000))
	return 0;

    return 1;
}

int xdr_post_file_so_t(XDR *x, post_file_so_t *pfp)
{
    if(!xdr_wrapstring(x, &pfp->password))
	return 0;

    if(!xdr_u_long(x, &pfp->svc_num_ref))
	return 0;

    if(!xdr_wrapstring(x, &pfp->filename))
	return 0;

    if(!xdr_int(x, &pfp->is_a_proc))
	return 0;

    if(!xdr_file_t(x, &pfp->file_so))
	return 0;

    return 1;
}
