#include "passwords_t.h"

int xdr_passwords_t(XDR *x, passwords_t *pp)
{
    if(!xdr_wrapstring(x, &pp->old_password))
	return 0;

    if(!xdr_wrapstring(x, &pp->new_password))
	return 0;

    return 1;
}

