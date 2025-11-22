#ifndef __utente_h
#define __utente_h

#include <rpc/rpc.h>

#define BANCA_PROG_NUM ((u_long) 30000001)
#define BANCA_VERS_NUM ((u_long) 1)

#define ISCRIVITI ((u_long) 3)
#define LEGGISALDO ((u_long) 4)
#define DEPOSITA ((u_long) 5)
#define PRELEVA ((u_long) 6)
#define CANCELLATI ((u_long) 7)

#define LEGGILISTAUTENTI ((u_long) 8)

#define USERNAME_CHARS 6
#define PIN_DIGITS 4

typedef struct utente {
    char username[USERNAME_CHARS + 1];
    char pin[PIN_DIGITS + 1];
    double saldo;
    u_int l_cognome;
    char *cognome;
    u_int l_nome;
    char *nome;
} utente;

typedef struct operazione {
    char username[USERNAME_CHARS + 1];
    char pin[PIN_DIGITS + 1];
    double quantita;    
} operazione;

typedef struct risposta {
    u_int l_messaggio;
    char *messaggio;
    utente *user_info;
} risposta;

void destroyer_utente(void *up);
int xdr_utente_enc(XDR *x, utente *up);
int xdr_utente_dec(XDR *x, utente *up);
int xdr_operazione(XDR *x, operazione *op);
int xdr_risposta_enc(XDR *x, risposta *rp);
int xdr_risposta_dec(XDR *x, risposta *rp);

void StampaUtente(utente *up);

#endif
