#include "myfunc.h"
#include "clientlist.h"

/*
int main(void)
{
    client_list clist;
    struct sockaddr_in cliaddr;

    InitList(clist);

    cliaddr.sin_port = 55;
    InsertClient(clist, &cliaddr);
    cliaddr.sin_port = 58;
    InsertClient(clist, &cliaddr);
    PrintL(clist);
}
*/

void InitList(client_list clist)
{
    bzero(clist, sizeof(client_list));
}

void InsertClient(client_list clist, struct sockaddr_in *newclient)
{
    int i;

    for(i=0; i<MAXCLIENTS; i++)
	if(clist[i].sin_port == 0) {
	    memcpy(clist + i, newclient, sizeof(struct sockaddr_in));
	    return;
	}
    err_quit("full list client");
}

void RemoveClient(client_list clist, struct sockaddr_in *newclient)
{
    
}

void SendToClients(int sockfd, client_list clist, char *sendline, int n)
{
    int i;
    int len = sizeof(struct sockaddr_in);

    for(i=0; i<MAXCLIENTS; i++)
	if(clist[i].sin_port != 0)
	    Sendto(sockfd, sendline, n, 0, (SA *) clist + i, len);
}

void PrintL(client_list clist)
{
    int i;

    for(i=0; i<MAXCLIENTS; i++)
	printf("%d ", clist[i].sin_port);
    printf("\n");
}
