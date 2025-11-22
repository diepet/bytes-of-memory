#ifndef __UNIVERSAL_RPC
#define __UNIVERSAL_RPC

#include <stdio.h>
#include <rpc/rpc.h>
#include "service.h"

#define UNIV_PROG ((u_long) 3000003)
#define UNIV_VERS ((u_long) 1)

#define LIST_SERVICES  ((u_long) 111)
#define ADD_SERVICE    ((u_long) 112)
#define REMOVE_SERVICE ((u_long) 113)
#define CHANGE_PASSWD  ((u_long) 114)
#define GET_SO         ((u_long) 115)
#define POST_SO        ((u_long) 116)

#define MAXNAME 128

#define SO_DIR "./"

typedef struct op_service {
    char *password;
    service *svc;
} op_service;

typedef struct univ_svr_reply {
    char *msg;
    int download_so_func;
    int download_so_in;
    int download_so_out;
} univ_svr_reply;

typedef struct op_num_service {
    char *password;
    u_long num_svc;
} op_num_service;

typedef struct passwords {
    char *old_password;
    char *new_password;
} passwords;

typedef struct file_t {
    u_int size;
    char *content;
} file_t;

typedef struct post_file_so_t {
    char *password;
    u_long svc_num_ref;
    char *filename;
    int is_a_proc;
    file_t file_so;
} post_file_so_t;

typedef struct so_type {
    void *handle;
    char *(*new)(void);
    int (*print)(FILE *fp, char *obj);
    int (*scan)(FILE *fp, char *obj);
    void (*destroy)(char *obj);
    xdrproc_t filter;
} so_type;

int xdr_op_service(XDR *x, op_service *op_svc);
int xdr_univ_svr_reply(XDR *x, univ_svr_reply *reply);
int xdr_op_num_service(XDR *x, op_num_service *op_n_svc);
int xdr_passwords(XDR *x, passwords *pp);
int xdr_file_t(XDR *x, file_t *fp);
int xdr_post_file_so_t(XDR *x, post_file_so_t *pfp);

#ifdef DEBUG
	#define dprintf(x,y) fprintf(stderr,x,y)
#else
	#define dprintf(x,y)  
#endif // DEBUG

#endif // __UNIVERSAL_RPC
