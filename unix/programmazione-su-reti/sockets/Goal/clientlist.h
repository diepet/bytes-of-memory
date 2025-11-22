#ifndef __clientlist_h
#define __clientlist_h

/*
typedef struct client_node *client_list;
struct client_node {
    struct sockaddr_in cliaddr;
    client_list *next;
} client_node;
*/

#define MAXCLIENTS 16

typedef struct sockaddr_in client_list[MAXCLIENTS];

void InitList(client_list clist);
void InsertClient(client_list clist, struct sockaddr_in *newclient);
void RemoveClient(client_list clist, struct sockaddr_in *newclient);
void SendToClients(int sockfd, client_list clist, char *sendline, int n);

void PrintL(client_list clist);

#endif
