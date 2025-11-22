#include <stdio.h>
#include <rpc/rpc.h>
#include "list.h"
#include "banca.h"

static list list_utenti;
static char *passwd = "pippa";

static char *msg_ok = "Operazione effettuata\n";
static char *msg_username_presente = "Username già utilizzato\n";

// risposta *
char *iscrizione(utente *nuovo_utente);
// risposta *
char *leggi_saldo(operazione *op);
// risposta *
char *deposita(operazione *op);
// risposta *
char *preleva(operazione *op);
// risposta *
char *cancellazione(operazione *nuovo_utente);
// list *
char *leggi_lista_utenti(char *passwd);

static utente *_cerca_utente(char *username);
static int _controlla_pin_(utente *up, char *pin);

int main(void)
{
	
	int res;
	
	InitList(&list_utenti, sizeof(utente), destroyer_utente,
		 (xdrproc_t) xdr_utente);

	res=registerrpc(BANCA_PROG_NUM, BANCA_VERS_NUM, 
			ISCRIVITI, iscrizione, xdr_utente, xdr_risposta);

	res=registerrpc(BANCA_PROG_NUM, BANCA_VERS_NUM, 
			LEGGISALDO, leggi_saldo, xdr_operazione, xdr_risposta);

	res=registerrpc(BANCA_PROG_NUM, BANCA_VERS_NUM, 
			DEPOSITA, deposita, xdr_operazione, xdr_risposta);

	res=registerrpc(BANCA_PROG_NUM, BANCA_VERS_NUM, 
			PRELEVA, preleva, xdr_operazione, xdr_risposta);

	res=registerrpc(BANCA_PROG_NUM, BANCA_VERS_NUM, 
			CANCELLATI, cancellazione, xdr_operazione, xdr_risposta);

	res=registerrpc(BANCA_PROG_NUM, BANCA_VERS_NUM, 
			LEGGISALDO, leggi_saldo, xdr_operazione, xdr_risposta);


	svc_run();
	fprintf(stderr,"Error: svc_run returned\n");
	exit(1);
}

// risposta *
char *iscrizione(utente *nuovo_utente)
{
    static risposta risp;
    utente *nuovo_utente_allocato;

    if(_cerca_utente(nuovo_utente->username)) {
	risp.messaggio = msg_username_presente;
	risp.l_messaggio = strlen(msg_username_presente);
    } else {
	node_pointer new_node;

	risp.messaggio = msg_ok;
	risp.l_messaggio = strlen(msg_ok);

	if(!(nuovo_utente_allocato = 
	     (utente *) malloc(sizeof(utente)))) {
	    fprintf(stderr, "malloc error in iscrizione()\n");
	    exit(-1);
	}

	strcpy(nuovo_utente_allocato->username, nuovo_utente->username);
	strcpy(nuovo_utente_allocato->pin, nuovo_utente->pin);
	nuovo_utente_allocato->saldo = nuovo_utente->saldo;
	nuovo_utente_allocato->l_cognome = nuovo_utente->l_cognome;
	if(!(nuovo_utente_allocato->cognome = 
	     (char *) malloc(sizeof(char) * nuovo_utente->l_cognome))) {
	    fprintf(stderr, "malloc error in iscrizione()\n");
	    exit(-1);
	}
	strcpy(nuovo_utente_allocato->cognome, nuovo_utente->cognome);
	nuovo_utente_allocato->l_nome = nuovo_utente->l_nome;
	if(!(nuovo_utente_allocato->nome = 
	     (char *) malloc(sizeof(char) * nuovo_utente->l_nome))) {
	    fprintf(stderr, "malloc error in iscrizione()\n");
	    exit(-1);
	}
	strcpy(nuovo_utente_allocato->cognome, nuovo_utente->cognome);

	new_node = MakeNodeFromObj(nuovo_utente_allocato);
	InsertNode(&list_utenti, new_node);
    }
    risp.user_info = nuovo_utente;

    return (char *) &risp;
}

// risposta *
char *leggi_saldo(operazione *op)
{
    static risposta risp;
    utente *up;

    if(up = _cerca_utente(op->username)) {
	risp.messaggio = msg_username_presente;
	risp.l_messaggio = strlen(msg_username_presente);
	risp.user_info = up;
	
    } else {
	risp.messaggio = msg_ok;
	risp.l_messaggio = strlen(msg_ok);
// 	risp.user_info = op->user_  
    }

    return (char *) &risp;
}

// risposta *
char *deposita(operazione *op)
{

}

// risposta *
char *preleva(operazione *op)
{
 
}

// risposta *
char *cancellazione(operazione *nuovo_utente)
{

}

// list *
char *leggi_lista_utenti(char *passwd)
{

}

static utente *_cerca_utente(char *username)
{
    utente *up;

    for_each_obj_in_list(up, list_utenti) {
	if(strcmp(username, up->username) == 0)
	    return up;
    }
    return NULL;
}

static int _controlla_pin_(utente *up, char *pin)
{
    return (!strcmp(up->pin, pin));
}


