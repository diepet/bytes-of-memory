#include <stdio.h>
#include "db.h"
#include "server.h"

static db_nodo_t *start = NULL;

static _add_to_list(db_nodo_t **head, giocatore_t *giocatore);

db_nodo_t * nome_1_svc(char **nome, struct svc_req *req)
{
    db_nodo_t *ptr = start;
    db_nodo_t *matched = NULL;
    
    while(ptr) {
	if(strcmp(ptr->giocatore.nome, *nome) == 0)
	    _add_to_list(&matched, &ptr->giocatore);
	ptr = ptr->next;
    }
    
    if(!matched) {
	if(!(matched = (db_nodo_t *) malloc(sizeof(db_nodo_t)))) {
	    fprintf(stderr, "malloc error\n");
	    exit(-1);
	}
	bzero(&matched->giocatore, sizeof(giocatore_t));
    }

    return matched;
}

db_nodo_t * cognome_1_svc(char **cognome, struct svc_req *req)
{
    db_nodo_t *ptr = start;
    db_nodo_t *matched = NULL;
    
    while(ptr) {
	if(strcmp(ptr->giocatore.cognome, *cognome) == 0)
	    _add_to_list(&matched, &ptr->giocatore);
	ptr = ptr->next;
    }
    
    if(!matched) {
	if(!(matched = (db_nodo_t *) malloc(sizeof(db_nodo_t)))) {
	    fprintf(stderr, "malloc error\n");
	    exit(-1);
	}
	bzero(&matched->giocatore, sizeof(giocatore_t));
    }

    return matched;
}

db_nodo_t * ruolo_1_svc(char **ruolo, struct svc_req *req)
{
    db_nodo_t *ptr = start;
    db_nodo_t *matched = NULL;
    
    while(ptr) {
	if(strcmp(ptr->giocatore.ruolo, *ruolo) == 0)
	    _add_to_list(&matched, &ptr->giocatore);
	ptr = ptr->next;
    }
    
    if(!matched) {
	if(!(matched = (db_nodo_t *) malloc(sizeof(db_nodo_t)))) {
	    fprintf(stderr, "malloc error\n");
	    exit(-1);
	}
	bzero(&matched->giocatore, sizeof(giocatore_t));
    }

    return matched;
}

db_nodo_t * salario_1_svc(int *salario, struct svc_req *req)
{
    db_nodo_t *ptr = start;
    db_nodo_t *matched = NULL;
    
    while(ptr) {
	if(ptr->giocatore.salario > *salario)
	    _add_to_list(&matched, &ptr->giocatore);
	ptr = ptr->next;
    }
    
    if(!matched) {
	if(!(matched = (db_nodo_t *) malloc(sizeof(db_nodo_t)))) {
	    fprintf(stderr, "malloc error\n");
	    exit(-1);
	}
	bzero(&matched->giocatore, sizeof(giocatore_t));
    }

    return matched;
}

void * aggiunta_1_svc(giocatore_t *aggiunta, struct svc_req *req)
{
    _add_to_list(&start, aggiunta);
}

static _add_to_list(db_nodo_t **head, giocatore_t *aggiunta)
{
    db_nodo_t *nuovo = (db_nodo_t *) malloc(sizeof(db_nodo_t));

    if(!nuovo) {
	fprintf(stderr, "malloc error in _add_to_list\n");
	exit(-1);
    }

    strcpy(nuovo->giocatore.nome, aggiunta->nome);
    strcpy(nuovo->giocatore.cognome, aggiunta->cognome);
    strcpy(nuovo->giocatore.ruolo, aggiunta->ruolo);
    nuovo->giocatore.salario = aggiunta->salario;
    
    nuovo->next = *head;
    *head = nuovo;
}

