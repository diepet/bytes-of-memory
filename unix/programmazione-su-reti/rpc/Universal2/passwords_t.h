#ifndef __PASSWORDS_T_H
#define __PASSWORDS_T_H

#include <rpc/rpc.h>

typedef struct passwords_t {
    char *old_password;
    char *new_password;
} passwords_t;

int xdr_passwords_t(XDR *x, passwords_t *pp);

#endif
