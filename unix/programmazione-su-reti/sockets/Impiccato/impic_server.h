#ifndef __impic_server_h
#define __impic_server_h

#include "myfunc.h"

#define LISTENQ 5
#define FILE_PAROLE "parole.imp"
#define STRINGA_FINE_FILE "$\n"

typedef struct fd_list_node *fd_list;
typedef struct fd_list_node {
    int filed;
    char *indovina;
    char *indovinati;
    int tentativi_rimanenti;
    fd_list next;
} fd_list_node;

fd_list MakeList(int init_max_fd);

int Filed(fd_list ptr);
char *StringaScoperta(fd_list ptr);
char *StringaDaIndovinare(fd_list ptr);
int CaratteriIndovinati(fd_list ptr);
int TentativiRimanenti(fd_list ptr);

int ControllaCarattere(fd_list ptr, char ch);
int ControllaStringa(fd_list ptr, char *s);
void DecrementaTentativi(fd_list ptr);
void SettaStringaDaIndovinare(fd_list ptr, char *s);
void SettaTentativi(fd_list ptr, int tentativi);

void InsertInList(fd_list ptr, int fd, char *string, int tentativi);
void RemoveFromListNextOf(fd_list node);
fd_list NextOf(fd_list node);
void PrintList(fd_list ptr);
int MakeSetFromList(fd_set *set, fd_list ptr);

#endif
