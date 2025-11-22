#include "myfunc.h"
#include "zodiac.h"

#define LISTENQ 5
#define ERR_SEGNO "Segno non esistente!\n"

typedef struct fd_list_node *fd_list_pointer;
typedef struct fd_list_node {
    int filed;
    fd_list_pointer next;
} fd_list_node;

void InsertInList(fd_list_pointer ptr, int fd);
void RemoveFromListNextOf(fd_list_pointer node);
fd_list_pointer GiveMeNext(fd_list_pointer node);
fd_list_pointer MakeList(int init_max_fd);
int MakeSetFromList(fd_set *set, fd_list_pointer ptr);

void ScanClientList(fd_list_pointer head, fd_set *connected);

void InviaOroscopo(int currentfd, char *buffer);

int main(int argc, char *argv[])
{
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;

    int len;
    char address[20];
    char buffer[MAXLINE];
    fd_set connected;
    fd_list_pointer head;
    int maxfd;
    int selected;

    signal(SIGCHLD, SigChildAccept);


    listenfd = Socket(AF_INET, SOCK_STREAM, 0);

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(ZODIAC_PORT);

    Bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr));

    Listen(listenfd, LISTENQ);

    FD_ZERO(&connected);
    head = MakeList(listenfd);
    head->filed = listenfd;

    for(;;) {
	maxfd = MakeSetFromList(&connected, head);
	FD_SET(listenfd, &connected);
	if((selected = select(maxfd, &connected, NULL, NULL, NULL)) < 0)
	    err_sys("select error");
	if(FD_ISSET(listenfd, &connected)) {
	    if( (connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &len)) < 0)
		err_sys("Accepting error");
	    printf("\nEcho Server: Connection by %s from its port %d accepted\n", 
		   inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
		   ntohs(cliaddr.sin_port));
	    InsertInList(head, connfd);
	    selected--;
	}
	if(selected > 0) {
	    ScanClientList(head, &connected);
	}
    }
}

void InsertInList(fd_list_pointer head, int fd)
{
    fd_list_pointer new_node;

    if(fd >= 0 && fd < FD_SETSIZE) {
	if((new_node = (fd_list_pointer) malloc(sizeof(fd_list_node))) == NULL)
	    err_sys("malloc error");
	new_node->filed = fd;
	new_node->next = head->next;
	head->next = new_node;
    }
}

void RemoveFromListNextOf(fd_list_pointer node)
{
    fd_list_pointer r;

    if(node) {
	r = node->next;
	node->next = r->next;
	free(r);
    }
}

fd_list_pointer GiveMeNext(fd_list_pointer node)
{
    return (node) ? node->next : NULL;
}

fd_list_pointer MakeList(int init_max_fd)
{
    fd_list_pointer head;

    if(init_max_fd < 0 || init_max_fd >= FD_SETSIZE) return NULL;

    if((head = malloc(sizeof(fd_list_node))) == NULL)
	err_sys("malloc error");
    head->filed = init_max_fd;
    head->next = NULL;
    return head;
}

int MakeSetFromList(fd_set *set, fd_list_pointer ptr)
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

void ScanClientList(fd_list_pointer head, fd_set *connected)
{
    fd_list_pointer prev, cur = head;
    int currentfd;
    char buffer[MAXLINE];
    struct sockaddr_in cliaddr;
    char address[20];
    socklen_t len;

    while(cur->next) {
	prev = cur;
	cur = cur->next;
	currentfd = cur->filed;

	if(FD_ISSET(currentfd, connected)) {
	    if(readline(currentfd, buffer, MAXLINE) > 0) {
		buffer[strlen(buffer) - 1] = '\0';
		InviaOroscopo(currentfd, buffer);
	    } else {
		len = sizeof(cliaddr);
		Getpeername(currentfd, (struct sockaddr *) &cliaddr, &len);
		printf("Echo Server: Connection by %s from its port %d terminated\n", 
		       inet_ntop(AF_INET, &cliaddr.sin_addr, address, 20), 
		       ntohs(cliaddr.sin_port));
		close(currentfd);
		FD_CLR(currentfd, connected);
		cur = prev;
		RemoveFromListNextOf(prev);
	    }
	}
    }
}

void InviaOroscopo(int currentfd, char *buffer)
{
    int fdr;
    const char *segno = FileSegno(buffer);
    char fileline[MAXLINE];

    if(segno) {
	if((fdr = open(segno, O_RDONLY)) == -1) 
	    err_sys("errore apertura file %s", segno);
	while((readline(fdr, fileline, MAXLINE)) > 0) {
	    printf("Riga: %s", fileline);
	    writen(currentfd, fileline, strlen(fileline));
	}
    } else {
	printf("Riga: %s", ERR_SEGNO);	
	writen(currentfd, ERR_SEGNO, strlen(ERR_SEGNO));
    }
    printf("Riga: %s", QUIT_OROSCOPO);	
    writen(currentfd, QUIT_OROSCOPO, strlen(QUIT_OROSCOPO));
}



