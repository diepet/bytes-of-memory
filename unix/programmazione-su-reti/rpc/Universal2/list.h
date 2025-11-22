#ifndef __list_h
#define __list_h

#include <sys/types.h>
#include <rpc/rpc.h>

typedef void *(*new_proc_t)(void);
typedef void (*destroyer_proc_t)(void *);
typedef struct node *node_pointer;

typedef struct supernode {
    size_t size_obj;
    u_int num_obj;
    new_proc_t new_obj;
    destroyer_proc_t destroyer_obj;
    xdrproc_t xdr_filter_obj;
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

void InitList(list *l, size_t size, new_proc_t new,
	      destroyer_proc_t destroyer, xdrproc_t xdr_filter);
// funzioni d'accesso ai dati della struttura supernode 
size_t GetSizeObjs(list *l);
u_int GetNumberObjsIn(list *l);
new_proc_t GetNewObjFunc(list *l);
destroyer_proc_t GetDestroyer(list *l);
xdrproc_t GetXdrFilter(list *l);
node_pointer FirstNode(list *l);

void SetNewObjFunc(list *l, new_proc_t new);
void SetDestroyer(list *l, destroyer_proc_t destroyer);
void SetXdrFilter(list *l, xdrproc_t xdr_filter);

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
