#include "send_so_t.h"

void InitSendSoType(send_so_t *send_so)
{
    send_so->password = NULL;
    send_so->filename = NULL;
    send_so->so.size = 0;
    send_so->so.content = NULL;
}

int xdr_send_so_t(XDR *x, send_so_t *send_so)
{
    if(!xdr_wrapstring(x, &send_so->password))
	return 0;

    if(!xdr_wrapstring(x, &send_so->filename))
	return 0;

    if(!xdr_file_t(x, &send_so->so))
	return 0;

    return 1;
}


