/* 4.8 Liste doppiamente concatenate */

#include <stdio.h>

typedef struct {
		 int dati;
		 /* altri campi... */
	       } elemento;

typedef struct nodo *node_pointer;
typedef struct nodo {
	node_pointer linksx;
	elemento item;
	node_pointer linksx;
}

void dinsert(node_pointer nodo, node_pointer nuovonodo);
void ddelete(node_pointer nodo, node_pointer deleted);

void main()
{

}

void dinsert(node_pointer nodo, node_pointer nuovonodo)
{
/* inserisce un nuovo nodo a destra di nodo */
    nuovonodo->linksx = nodo;
    nuovonodo->linkdx = nodo->linksx;
    nodo->linkdx->linksx = nuovonodo;
    nodo->linkdx = nuovonodo;
}

void dinsert(node_pointer nodo, node_pointer deleted)
{
/* cancella un nodo da una lista doppiamente concatenata */
    if(nodo == deleted)
	printf("Eliminazione nodo di testa non permessa.\n");
    else {
	deleted->linksx->linkdx = deleted->linkdx;
	deleted->linkdx->linksx = deleted->linksx;
	free(deleted);
    }
}