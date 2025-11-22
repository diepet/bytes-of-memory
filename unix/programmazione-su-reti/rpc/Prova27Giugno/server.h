#ifndef __SERVER_H
#define __SERVER_H

typedef struct nodo_msg {
    char msg[160];
    struct nodo_msg *next;
} nodo_msg;

typedef struct utente {
    char nome[80];
    char password[10];
    int  n_msg;
    nodo_msg *start;
} utente;

#endif // __SERVER_H
