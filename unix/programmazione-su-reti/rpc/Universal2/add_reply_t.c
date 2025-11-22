#include "add_reply_t.h"

void InitReply(add_reply_t *reply)
{
    reply->msg = NULL;
    InitList(&reply->missing_so, sizeof(char *), (new_proc_t) NewString,
	     DestroyString, (xdrproc_t) xdr_wrapstring);    
}

add_reply_t *NewReply(void)
{
    add_reply_t *reply = (add_reply_t *) malloc(sizeof(add_reply_t));

    if(!reply) {
	fprintf(stderr, "malloc error in NewReply\n");
	exit(1);
    }

    reply->msg = NULL;
    InitList(&reply->missing_so, sizeof(char *), (new_proc_t) NewString,
	     DestroyString, (xdrproc_t) xdr_wrapstring);    
}

void PrintAddReply(add_reply_t *reply)
{
    char **s;

    printf("%s", reply->msg);
    for_each_obj_in_list(s, reply->missing_so)
	printf("%s ", *s);
    printf("\n");
}

int xdr_add_reply_t(XDR *x, add_reply_t *reply)
{
    if(!xdr_wrapstring(x, &reply->msg))
	return 0;

    if(!xdr_list(x, &reply->missing_so))
	return 0;

    return 1;
}

char **NewString(void)
{
    char **s = (char **) malloc(sizeof(char *));

    if(!s) {
	fprintf(stderr, "malloc error in NewString\n");
	exit(1);
    }

    *s = NULL;
    
    return s;
}

void DestroyString(void *sp)
{
    char **s = sp;

    free(*s);
    free(s);
}

void AddMissingSo(add_reply_t *reply, char *filename)
{
    char **miss_so = NewString();

    if(!(*miss_so = (char *) malloc((strlen(filename) + 1) * sizeof(char)))) {
	fprintf(stderr, "malloc error in AddMissingSo");
	exit(1);
    }

    strcpy(*miss_so, filename);

    InsertNode(&reply->missing_so, MakeNodeFromObj(miss_so));
}

