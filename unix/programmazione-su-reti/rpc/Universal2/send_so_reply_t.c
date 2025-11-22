#include "send_so_reply_t.h"

int xdr_send_so_reply_t(XDR *x, send_so_reply_t *reply)
{
    if(!xdr_wrapstring(x, &reply->msg))
	return 0;

    if(!xdr_int(x, &reply->result))
	return 0;

    return 1;
}
