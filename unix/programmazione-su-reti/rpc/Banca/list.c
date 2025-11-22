#include <stdio.h>
#include "list.h"

void PrintListInteger(list *l);

static void _default_destroyer(void *p);
static int _xdr_size_t(XDR *x, size_t *s);
static void _AllocateMemoryForList(list *l);

/*
int main(void)
{
    int x = 15;
    int a = 5, b = 8, c = 9, i;
    int *p;
    list l;
    node_pointer np;

    InitList(&l, sizeof(int), NULL, NULL);

    for(i=0; i<6; i++) {
	p = (int *) malloc(sizeof(int));
	*p = x++;
	np = MakeNodeFromObj(p);
	InsertNode(&l, np);
	PrintListInteger(&l);
    }

    p = GetObjOfNode(np);
    printf("Oggetto letto di np:%d\n", *p);

    np = FirstNode(&l);
    DeleteNode(&l, np, np->next);
    PrintListInteger(&l);

    DestroyList(&l);
    InsertObj(&l, (void *) &a);

    printf("Number:%d\n", GetNumberObjsIn(&l));

    PrintListInteger(&l);
}
*/

void InitList(list *l, size_t size, destroyer_proc_t destroyer,
	      xdrproc_t xdr_filter_enc, xdrproc_t xdr_filter_dec)
{
    l->size_obj = size;
    l->num_obj = 0;
    l->destroyer_obj = (destroyer) ? destroyer : _default_destroyer;
    l->xdr_filter_enc_obj = xdr_filter_enc;
    l->xdr_filter_dec_obj = xdr_filter_dec;
    l->first = NULL;
}

size_t GetSizeObjs(list *l)
{
    return l->size_obj;
}

u_int GetNumberObjsIn(list *l)
{
    return l->num_obj;
}

destroyer_proc_t GetDestroyer(list *l)
{
    return l->destroyer_obj;
}

xdrproc_t GetXdrFilterEncode(list *l)
{
    return l->xdr_filter_enc_obj;
}

xdrproc_t GetXdrFilterDecode(list *l)
{
    return l->xdr_filter_dec_obj;
}

node_pointer FirstNode(list *l)
{
    return l->first;
}

void SetDestroyer(list *l, destroyer_proc_t destroyer)
{
    l->destroyer_obj = destroyer;
}

void SetXdrFilterEncode(list *l, xdrproc_t xdr_filter)
{
    l->xdr_filter_enc_obj = xdr_filter;
}

void SetXdrFilterDecode(list *l, xdrproc_t xdr_filter)
{
    l->xdr_filter_dec_obj = xdr_filter;
}

node_pointer NextNode(node_pointer np)
{
    return np->next;
}

node_pointer MakeNodeFromObj(void *obj)
{
    node_pointer new_node = (node_pointer) malloc(sizeof(node));

    if(!new_node) {
	fprintf(stderr, "malloc error in MakeNodeFromObj\n");
	exit(-1);
    }

    new_node->next = NULL;
    new_node->info_node = NULL;
    new_node->obj = obj;

    return new_node;
}

void InsertNode(list *l, node_pointer np)
{
    np->next = l->first;
    np->info_node = l;
    l->first = np;
    l->num_obj++;
}

void *GetObjOfNode(node_pointer np)
{
    return np->obj;
}

void InsertObj(list *l, void *obj)
{
    node_pointer new_node = (node_pointer) malloc(sizeof(node));
    void *new_obj = (void *) malloc(l->size_obj);

    if(!new_node || !new_obj) {
	fprintf(stderr, "malloc error in InsertObj\n");
	exit(-1);
    }

    memcpy(new_obj, obj, l->size_obj);
    new_node->next = l->first;
    new_node->info_node = l;
    new_node->obj = new_obj;
    l->first = new_node;
    l->num_obj++;
}

void DeleteNode(list *l, node_pointer prev, node_pointer np)
{
    node_pointer *p;

    if(np == l->first) 
	p = &l->first;
    else if(prev->next == np) 
	p = &prev->next;
    else {
	fprintf(stderr, "error passing arguments to DeleteObj\n");
	exit(-1);
    }
    (*p) = np->next;
    (l->destroyer_obj)(np->obj);
    free(np);	
    l->num_obj--;
}

void DestroyList(list *l)
{
    node_pointer prev, p = l->first;

    while(p) {
	prev = p;
	p = p->next;
	l->destroyer_obj(prev->obj);
	free(prev);
    }
    l->first = NULL;
    l->num_obj = 0;
}

int xdr_list(XDR *x, list *l)
{
    node_pointer lp;
    int i;

    if(!_xdr_size_t(x, &l->size_obj))
	return 0;

    if(!xdr_u_int(x, &l->num_obj))
	return 0;

    if(!l->first) _AllocateMemoryForList(l);

    for_each_node_in_list(lp, *l) 
	if(!(l->xdr_filter_enc_obj)(x, lp->obj))
	    return 0;

    return 1;
}

int xdr_list_enc(XDR *x, list *l)
{
    node_pointer lp;
    int i;

    if(!_xdr_size_t(x, &l->size_obj))
	return 0;

    if(!xdr_u_int(x, &l->num_obj))
	return 0;

    for_each_node_in_list(lp, *l) 
	if(!(l->xdr_filter_enc_obj)(x, lp->obj))
	    return 0;

    return 1;
}

int xdr_list_dec(XDR *x, list *l)
{
    node_pointer lp;
    int i;

    if(!_xdr_size_t(x, &l->size_obj))
	return 0;

    if(!xdr_u_int(x, &l->num_obj))
	return 0;

    _AllocateMemoryForList(l);

    for_each_node_in_list(lp, *l) 
	if(!(l->xdr_filter_dec_obj)(x, lp->obj))
	    return 0;

    return 1;
}

static void _default_destroyer(void *p)
{
    free(p);
}

static int _xdr_size_t(XDR *x, size_t *s)
{
    return(xdr_u_int(x, (u_int *) s));
}

// Alloca memoria per una lista da filtrare in ricezione.
// NOTA: Spesso, i filtri di oggetti di dimensione dinamica
//       vanno a controllare se campi puntatori dell'oggetto (che 
//       puntano a zone di memoria allocate dinamicamente) hanno 
//       valore NULL per decidere se allocare o meno ulteriori 
//       zone di memoria di grandezza definita da altri campi 
//       dell'oggetto o da qualche altra parte.
//       La _AllocateMemoryForList() per permettere a questi filtri di
//       decidere di allocare ulteriore memoria per questi nuovi oggetti
//       va ad azzerare con la funzione bzero() gli spazi di memoria
//       allocati per i campi dei nuovi oggetti.
//       In questo modo i filtri quando faranno il controllo su i
//       campi puntatore dell'oggetto troveranno il valore NULL,
//       decidendo così di allocare ulteriore memoria per il
//       nuovo oggetto.
static void _AllocateMemoryForList(list *l)
{
    size_t s_obj = l->size_obj;
    u_int n_nodes = l->num_obj;
    int i;
    node_pointer new_node;
    
    l->first = NULL;
    for(i=0; i<n_nodes; i++) {
	if(!(new_node = (node_pointer) malloc(sizeof(node)))) {
	    fprintf(stderr, "malloc error in _AllocateMemoryForList\n");
	    exit(-1);
	}
	new_node->next = l->first;
	new_node->info_node = l;
	if(!(new_node->obj = (void *) malloc(s_obj))) {
	    fprintf(stderr, "malloc error in _AllocateMemoryForList\n");
	    exit(-1);
	}
	bzero(new_node->obj, s_obj);
	l->first = new_node;
    }
}

void PrintListInteger(list *l)
{
    int *p;
    node_pointer np;
/*
    for_each_obj_in_list(p, *l) {
	printf("%d ", *p);
    }
*/
    for_each_node_in_list(np, *l) {
	printf("%d ", *(int *)np->obj);
    }

    printf("\n");
}

