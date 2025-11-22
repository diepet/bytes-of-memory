#ifndef __myfunc_h
#define __myfunc_h

#include	<sys/types.h>	/* basic system data types */
#include	<sys/socket.h>	/* basic socket definitions */
#include	<sys/time.h>	/* timeval{} for select() */
#include	<time.h>		/* timespec{} for pselect() */
#include	<netinet/in.h>	/* sockaddr_in{} and other Internet defns */
#include	<arpa/inet.h>	/* inet(3) functions */
#include        <netinet/tcp.h> /* for TCP_xxx defines */
#include        <netdb.h>
#include	<errno.h>
#include	<fcntl.h>		/* for nonblocking */
#include	<netdb.h>
#include	<signal.h>
#include	<stdio.h>
#include	<stdlib.h>
#include	<string.h>
#include	<sys/stat.h>	/* for S_xxx file mode constants */
#include	<sys/uio.h>		/* for iovec{} and readv/writev */
#include	<unistd.h>
#include	<sys/wait.h>
#include	<sys/un.h>		/* for Unix domain sockets */

//#define MAXLINE 16
#define MAXLINE 256

typedef struct sockaddr *SA;

/* routine per i socket */
int Socket(int domain, int type, int protocol);
int Bind(int sockfd, struct sockaddr *my_addr, socklen_t addrlen);
int Listen(int s, int backlog);
int Connect(int sockfd, const struct sockaddr *serv_addr, socklen_t addrlen);
void Getsockname(int s, struct sockaddr *name, socklen_t *namelen);
void Getpeername(int s, struct sockaddr *name, socklen_t *namelen);

/* routine per la gestione degli I/O */
ssize_t readn(int fd, void *vptr, size_t n);
ssize_t Readn(int fd, void *vptr, size_t nbytes);
static ssize_t my_read(int fd, char *ptr);
ssize_t readline(int fd, void *vptr, size_t maxlen);
ssize_t Readline(int fd, void *ptr, size_t maxlen);
ssize_t	writen(int fd, const void *vptr, size_t n);
void Writen(int fd, void *ptr, size_t nbytes);
ssize_t Recvfrom(int sockfd, void *buff, size_t nbytes, int flags, 
		 struct sockaddr *from, socklen_t *addrlen);
ssize_t Sendto(int sockfd, void *buff, size_t nbytes, int flags, 
		 struct sockaddr *to, socklen_t addrlen);
int Select(int n, fd_set *readfds, fd_set  *writefds, 
	   fd_set *exceptfds, struct timeval *timeout);

/* routine per la gestione dei segnali */
void SigChildAccept(int signo);

/* routine per la gestione degli errori */
void     err_dump(const char *, ...);
void     err_msg(const char *, ...);
void     err_quit(const char *, ...);
void     err_ret(const char *, ...);
void     err_sys(const char *, ...);

#endif




