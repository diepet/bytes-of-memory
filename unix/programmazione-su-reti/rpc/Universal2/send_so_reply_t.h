#ifndef __SEND_SO_REPLY_T_H
#define __SEND_SO_REPLY_T_H

#include <rpc/rpc.h>

typedef struct send_so_reply_t {
    char *msg;
    int result;
} send_so_reply_t;

int xdr_send_so_reply_t(XDR *x, send_so_reply_t *reply);

#endif
