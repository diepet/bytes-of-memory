#include <stdio.h>
#include "parole.h"

static nodo_t *start = NULL;

static nodo_t *_search(char *par);

int *add_1_svc(char *par, struct svc_req *req)
{
    nodo_t *ptr;

    if(ptr = _search(par)) {
	ptr->count++;
    } else {
	if(!(ptr = (nodo_t *) malloc(sizeof(nodo_t)))) {
	    fprintf(stderr, "malloc error\n");
	    exit(-1);
	}
	strcpy(ptr->parola, par);
	ptr->count = 1;
	ptr->next = start;
	start = ptr;
    }
    return &ptr->count;
}

int *search_1_svc(char *par, struct svc_req *req)
{
    static int result = 0;
    nodo_t *ptr;

    if(ptr = _search(par))
	return &ptr->count;
    else 
	return &result;	
}

int *remove_1_svc(char *par, struct svc_req *req)
{
    nodo_t *curr = start, *prev = start;
    static int result;

    while(curr) {
	if(strcmp(curr->parola, par) == 0) break;
	prev = curr;
	curr = curr->next;
    }
    
    if(!curr) {
	result = -1;
	return &result;
    }

    if(curr->count > 1) {
	curr->count--;
	return &curr->count;
    }

    result = 0;

    if(prev == curr)
	start = curr->next;
    else
	prev->next = curr->next;

    free(curr);

    return &result;
}

nodo_t *dump_1_svc(void *p, struct svc_req *req)
{
    static nodo_t empty = { "", -1, NULL };

    if(!start)
	return &empty;
    else
	return start;
}

static nodo_t *_search(char *par)
{
    nodo_t *ptr = start;
    
    while(ptr) {
	if(strcmp(ptr->parola, par) == 0) break;
	ptr = ptr->next;
    }

    return ptr;
}
