#include "get_reply_t.h"

void InitGetReply(get_reply_t *reply)
{
    reply->msg = NULL;
    reply->so.size = 0;
    reply->so.content = NULL;
}

int xdr_get_reply_t(XDR *x, get_reply_t *reply)
{
    if(!xdr_wrapstring(x, &reply->msg))
	return 0;

    if(!xdr_file_t(x, &reply->so))
	return 0;

    return 1;    
}
