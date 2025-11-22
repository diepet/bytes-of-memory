#ifndef __add_reply_t_h
#define __add_reply_t_h

#include "list.h"

typedef struct add_reply_t {
    char *msg;
    list missing_so;
} add_reply_t;

void InitReply(add_reply_t *reply);
add_reply_t *NewReply(void);
void PrintAddReply(add_reply_t *reply);
int xdr_add_reply_t(XDR *x, add_reply_t *reply);

char **NewString(void);
void DestroyString(void *p);

void AddMissingSo(add_reply_t *reply, char *filename);

#endif //add_reply_t_h
