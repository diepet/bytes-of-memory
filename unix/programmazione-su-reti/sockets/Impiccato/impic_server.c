#include "impic_server.h"
#include "myfunc.h"

fd_list MakeList(int listen_fd)
{
    fd_list head;

    if(listen_fd < 0 || listen_fd >= FD_SETSIZE) return NULL;

    if((head = malloc(sizeof(fd_list_node))) == NULL)
	err_sys("malloc error");
    head->filed = listen_fd;
    head->indovina = NULL;
    head->indovinati = NULL;
    head->tentativi_rimanenti = -1;
    head->next = NULL;
    return head;
}

int Filed(fd_list ptr)
{ 
    return (ptr) ? ptr->filed : -1;
}

char *StringaScoperta(fd_list ptr)
{ 
    return (ptr) ? ptr->indovina : NULL;
}

char *StringaDaIndovinare(fd_list ptr)
{ 
    return (ptr) ? ptr->indovinati : NULL;
}

int CaratteriIndovinati(fd_list ptr)
{
    int count, len;
    int i;

    if(ptr) {
	count = 0;
	len = strlen(ptr->indovinati);
	for(i=0; i<len; i++)
	    if(ptr->indovinati[i] != '_') count++;
	return count;
    } else return -1;
}

int TentativiRimanenti(fd_list ptr)
{
    return (ptr) ? ptr->tentativi_rimanenti : -1;
}

int ControllaCarattere(fd_list ptr, char ch)
{
    int i, len;
    int count;

    if(ptr) {
	count = 0;
	len = strlen(ptr->indovina);
	for(i=0; i<len; i++) {
	    if(ptr->indovina[i] == ch &&  ptr->indovinati[i] == '_') {
		ptr->indovinati[i] = ch;
		count++;
	    } else if(ptr->indovinati[i] == ch) return -1;
	}
	return count;
    } else err_quit("errore ControllaCarattere");
}

int ControllaStringa(fd_list ptr, char *s)
{
    if(ptr)
	if(strcmp(ptr->indovina, s) == 0) {
	    strcpy(ptr->indovinati, ptr->indovina);
	    return 1;
	} else 
	    return 0;
    else
	err_quit("errore ControllaStringa");
}

void DecrementaTentativi(fd_list ptr)
{
    if(ptr) ptr->tentativi_rimanenti--;
    else err_quit("errore DecrementaTentativi");
}

void SettaStringaDaIndovinare(fd_list ptr, char *s)
{
    int i, len;

    if(ptr) {
	len = strlen(s);
	free(ptr->indovina);
	free(ptr->indovinati);
	ptr->indovina = (char *) malloc(len + 1);
	strcpy(ptr->indovina, s);
	ptr->indovinati = (char *) malloc(len + 1);
	for(i=0; i<len; i++) ptr->indovinati[i] = '_';
	ptr->indovinati[len] = '\0';
    } else err_quit("errore SettaStringaDaIndovinare");
}

void SettaTentativi(fd_list ptr, int tentativi)
{
    if(ptr) ptr->tentativi_rimanenti = tentativi;
    else err_quit("errore SettaTentativi");
}

void InsertInList(fd_list head, int fd, char *string, int tentativi)
{
    fd_list new_node;
    int i, len;

    if(fd >= 0 && fd < FD_SETSIZE && string) {
	len = strlen(string);
	if((new_node = (fd_list) malloc(sizeof(fd_list_node))) == NULL)
	    err_sys("malloc error");

	new_node->filed = fd;

	if((new_node->indovina = (char *) malloc(len + 1)) == NULL)
	    err_sys("malloc error");
	strcpy(new_node->indovina, string);

	if((new_node->indovinati = (char *) malloc(len + 1)) == NULL)
	    err_sys("malloc error");
	for(i=0; i<len; i++) new_node->indovinati[i] = '_';
	new_node->indovinati[len] = '\0';
	
	new_node->tentativi_rimanenti = tentativi;
	new_node->next = head->next;
	head->next = new_node;
    } else err_quit("Inserimento di un nuovo nodo nella lista errato");
}

void RemoveFromListNextOf(fd_list node)
{
    fd_list r;

    if(node) {
	if((r = node->next) == NULL) err_quit("Non esiste il successore da cancellare al nodo");
	free(r->indovina);
	free(r->indovinati);
	node->next = r->next;
	free(r);
    } else err_quit("Cancellazione di un nuovo nodo errata");
}

fd_list NextOf(fd_list node)
{
    return (node) ? node->next : NULL;
}

void PrintList(fd_list ptr)
{
    printf("Lista=");
    while(ptr) {
	printf("fd:%d str:%s ind:%s tent:%d||", 
	       ptr->filed, 
	       ptr->indovina,
	       ptr->indovinati,
	       ptr->tentativi_rimanenti);
	ptr = ptr->next;
    }
    printf("\n");
}

int MakeSetFromList(fd_set *set, fd_list ptr)
{
    int maxfd = -1;

    FD_ZERO(set);
    while(ptr) {
	FD_SET(ptr->filed, set);
	if(maxfd < ptr->filed) maxfd = ptr->filed;
	ptr = ptr->next;
    }
    return maxfd + 1;
}
