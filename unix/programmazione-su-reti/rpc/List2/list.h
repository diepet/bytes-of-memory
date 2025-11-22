#ifndef __list_h
#define __list_h

#include <sys/types.h>
#include <rpc/rpc.h>

typedef void (*destroyer_proc_t)(void *);
typedef struct node *node_pointer;

typedef struct supernode {
    size_t size_obj;
    u_int num_obj;
    destroyer_proc_t destroyer_obj;
    xdrproc_t xdr_filter_enc_obj;
    xdrproc_t xdr_filter_dec_obj;
    node_pointer first;
} supernode;

typedef struct node {
    node_pointer next;
    supernode *info_node;
    void *obj;
} node;

typedef struct supernode list;

node_pointer __scroller;

#define for_each_node_in_list(p_node, l) for(p_node = (l).first; p_node; p_node = p_node->next)

#define for_each_obj_in_list(p_obj, l) for((__scroller = (l).first), (p_obj = ((__scroller) ? __scroller->obj : NULL)); __scroller; (__scroller = __scroller->next), (p_obj = ((__scroller) ? __scroller->obj : NULL)))

void InitList(list *l, size_t size, destroyer_proc_t destroyer,
	      xdrproc_t xdr_filter_enc, xdrproc_t xdr_filter_dec);
// funzioni d'accesso ai dati della struttura supernode 
size_t GetSizeObjs(list *l);
u_int GetNumberObjsIn(list *l);
destroyer_proc_t GetDestroyer(list *l);
xdrproc_t GetXdrFilterEncode(list *l);
xdrproc_t GetXdrFilterDecode(list *l);
node_pointer FirstNode(list *l);

void SetDestroyer(list *l, destroyer_proc_t destroyer);
void SetXdrFilterEncode(list *l, xdrproc_t xdr_filter);
void SetXdrFilterDecode(list *l, xdrproc_t xdr_filter);

node_pointer NextNode(node_pointer np);
node_pointer MakeNodeFromObj(void *obj);
void InsertNode(list *l, node_pointer np);
void *GetObjOfNode(node_pointer np);
void InsertObj(list *l, void *obj);
void DeleteNode(list *l, node_pointer prev, node_pointer np);
void DestroyList(list *l);

// Se la lista è vuota alloca la memoria necessaria per RICEVERE una lista
int xdr_list(XDR *x, list *l);

#endif


