#include "myfunc.h"

int Socket(int domain, int type, int protocol)
{
    int socketfd;

    if( (socketfd = socket(domain, type, protocol)) < 0)
	err_sys("Error opening socket");
}

int Bind(int sockfd, struct sockaddr *my_addr, socklen_t addrlen)
{
    if(bind(sockfd, my_addr, addrlen) < 0)
	err_sys("Error binding port");
}

int Listen(int s, int backlog)
{
    if(listen(s, backlog) < 0)
	err_sys("Error listening port");
}

int Connect(int sockfd, const struct sockaddr *serv_addr, socklen_t addrlen)
{
    if(connect(sockfd, serv_addr, addrlen) < 0)
	err_sys("Error connecting");
}
