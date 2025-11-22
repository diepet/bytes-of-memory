#ifndef __SEND_SO_T_H
#define __SEND_SO_T_H

#include "file_t.h"

typedef struct send_so_t {
    char *password;
    char *filename;
    file_t so;
} send_so_t;

void InitSendSoType(send_so_t *send_so);
int xdr_send_so_t(XDR *x, send_so_t *send_so);

#endif
