#ifndef __GET_REPLY_T
#define __GET_REPLY_T

#include <rpc/rpc.h>
#include "file_t.h"

typedef struct get_reply_t {
    char *msg;
    file_t so;
} get_reply_t;

void InitGetReply(get_reply_t *reply);
int xdr_get_reply_t(XDR *x, get_reply_t *reply);

#endif
