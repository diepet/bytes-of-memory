#include <stdio.h>
#include "minimail.h"
#include "server.h"

static utente tabella[10];
static int last_free = 0;

int * crea_1_svc(crea_input *inp, struct svc_req *req)
{
    static int result;
    int i;

    result = -1;

    if(last_free >= 10) return(&result);

    for(i=0; i<last_free; i++)
	if(!strcmp(tabella[i].nome, inp->nome)) 
	    return &result;
    
    strcpy(tabella[last_free].nome, inp->nome);
    strcpy(tabella[last_free].password, inp->password);
    tabella[last_free].n_msg = 0;
    tabella[last_free].start = NULL;

    result = last_free++;

    return (&result);
}

int * invia_1_svc(invia_input *inp, struct svc_req *req)
{

    static int result;
    nodo_msg* nuovo;
    

    result = -1;
    
    if(inp->id >= last_free) return (&result);
    
    nuovo=(nodo_msg*)malloc(sizeof(nodo_msg));
 
    strcpy(nuovo->msg, inp->msg);
    nuovo->next = tabella[inp->id].start;
    tabella[inp->id].start = nuovo;
    result=++tabella[inp->id].n_msg;
    
    return (&result);
}

char ** leggi_1_svc(leggi_input *inp, struct svc_req *req)
{
   static char *msg_letto = NULL;
   nodo_msg *prev, *curr;

   if(!msg_letto) 
       msg_letto = malloc(160);
  
   if(inp->id >= last_free) {
       strcpy(msg_letto, "ID INESISTENTE");
       return ((char **) &msg_letto);
   }

   if(strcmp(inp->password, tabella[inp->id].password)) {
       strcpy(msg_letto, "ERRORE PASSWORD");       
       return ((char **) &msg_letto);
   }

   if(tabella[inp->id].n_msg == 0) {
       strcpy(msg_letto, "MAIL BOX VUOTA!");       
       return ((char **) &msg_letto);
   }

   
   prev = curr = tabella[inp->id].start;
   while(curr->next) {
       prev = curr;
       curr = curr->next;
   }
   
   strcpy(msg_letto, curr->msg);
   free(curr);
   if(--tabella[inp->id].n_msg == 0) 
       tabella[inp->id].start = NULL;
   else
       prev->next = NULL;

   return ((char **) &msg_letto);
}

int * password_1_svc(password_input *inp, struct svc_req *req)
{
    static int result;
    result = -1;

    if(inp->id >= last_free) return (&result);

    if(strcmp(inp->vecchia, tabella[inp->id].password) )
	return( &result);

    strcpy(tabella[inp->id].password, inp->nuova);

    result = 0;
    return(&result);
}





