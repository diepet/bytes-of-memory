#include	<stdarg.h>		/* ANSI C header file */
#include	<syslog.h>		/* for syslog() */
#include        "myfunc.h"

/* ----------------------------------- */
/* Funzioni per la gestione dei socket */
/* ----------------------------------- */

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

void Getsockname(int s, struct sockaddr *name, socklen_t *namelen)
{
    if(getsockname(s, name, namelen) == -1) err_sys("getsockname error");
}

void Getpeername(int s, struct sockaddr *name, socklen_t *namelen)
{
    if(getpeername(s, name, namelen) == -1) err_sys("getsockname error");
}

/* ---------------------------------- */
/* Funzioni per la gestione degli I/O */
/* ---------------------------------- */

/* Read "n" bytes to a descriptor. */
ssize_t readn(int fd, void *vptr, size_t n)
{
	size_t	nleft;
	ssize_t	nread;
	char	*ptr;

	ptr = vptr;
	nleft = n;
	while (nleft > 0) {
		if ( (nread = read(fd, ptr, nleft)) < 0) {
			if (errno == EINTR)
				nread = 0;		/* and call read() again */
			else
				return(-1);
		} else if (nread == 0)
			break;				/* EOF */

		nleft -= nread;
		ptr   += nread;
	}
	return(n - nleft);		/* return >= 0 */
}

ssize_t Readn(int fd, void *ptr, size_t nbytes)
{
	ssize_t		n;

	if ( (n = readn(fd, ptr, nbytes)) < 0)
		err_sys("readn error");
	return(n);
}

static ssize_t my_read(int fd, char *ptr)
{
	static int	read_cnt = 0;
	static char	*read_ptr;
	static char	read_buf[MAXLINE];

	if (read_cnt <= 0) {
again:
		if ( (read_cnt = read(fd, read_buf, sizeof(read_buf))) < 0) {
			if (errno == EINTR)
				goto again;
			return(-1);
		} else if (read_cnt == 0)
			return(0);
		read_ptr = read_buf;
	}

	read_cnt--;
	*ptr = *read_ptr++;
	return(1);
}


ssize_t readline(int fd, void *vptr, size_t maxlen)
{
	int		n, rc;
	char	c, *ptr;

	ptr = vptr;
	for (n = 1; n < maxlen; n++) {
		if ( (rc = my_read(fd, &c)) == 1) {
			*ptr++ = c;
			if (c == '\n')
				break;	/* newline is stored, like fgets() */
		} else if (rc == 0) {
			if (n == 1)
				return(0);	/* EOF, no data read */
			else
				break;		/* EOF, some data was read */
		} else
			return(-1);		/* error, errno set by read() */
	}

	*ptr = 0;	/* null terminate like fgets() */
	return(n);
}

ssize_t Readline(int fd, void *ptr, size_t maxlen)
{
	ssize_t		n;

	if ( (n = readline(fd, ptr, maxlen)) < 0)
		err_sys("readline error");
	return(n);
}

/* Write "n" bytes to a descriptor. */
ssize_t	writen(int fd, const void *vptr, size_t n)
{
	size_t		nleft;
	ssize_t		nwritten;
	const char	*ptr;

	ptr = vptr;
	nleft = n;
	while (nleft > 0) {
		if ( (nwritten = write(fd, ptr, nleft)) <= 0) {
			if (errno == EINTR)
				nwritten = 0;		/* and call write() again */
			else
				return(-1);			/* error */
		}

		nleft -= nwritten;
		ptr   += nwritten;
	}
	return(n);
}
/* end writen */

void Writen(int fd, void *ptr, size_t nbytes)
{
	if (writen(fd, ptr, nbytes) != nbytes)
		err_sys("writen error");
}

ssize_t Recvfrom(int sockfd, void *buff, size_t nbytes, int flags, 
		 struct sockaddr *from, socklen_t *addrlen)
{
    ssize_t n;
    if((n = recvfrom(sockfd, buff, nbytes, flags, from, addrlen)) == -1)
	err_sys("recvfrom error");
    return n;
}

ssize_t Sendto(int sockfd, void *buff, size_t nbytes, int flags, 
		 struct sockaddr *to, socklen_t addrlen)
{
    ssize_t n;
    if((n = sendto(sockfd, buff, nbytes, flags, to, addrlen)) == -1)
	err_sys("sendto error");
    return n;
}

ssize_t Recv(int sockfd, void *buff, size_t nbytes, int flags)
{
    ssize_t n;
    if((n = recv(sockfd, buff, nbytes, flags)) == -1)
	err_sys("recv error");
    return n;
}

ssize_t Send(int sockfd, void *buff, size_t nbytes, int flags)
{
    ssize_t n;
    if((n = send(sockfd, buff, nbytes, flags)) == -1)
	err_sys("sendto error");
    return n;
}

/* ------------------------------------ */
/* Funzioni per la gestione dei segnali */
/* ------------------------------------ */

void SigChildAccept(int signo)
{
/*
    pid_t pid;
    
    while((pid = waitpid(-1, NULL, WNOHANG)) > 0);
    if(pid == -1) err_sys("waitpid error");
*/
    while(waitpid(-1, NULL, WNOHANG) > 0);
}

/* ------------------------------------------------ */
/* Funzioni per la gestione degli errori di Stevens */
/* ------------------------------------------------ */

int		daemon_proc;		/* set nonzero by daemon_init() */

static void	err_doit(int, int, const char *, va_list);

/* Nonfatal error related to a system call.
 * Print a message and return. */

void
err_ret(const char *fmt, ...)
{
	va_list		ap;

	va_start(ap, fmt);
	err_doit(1, LOG_INFO, fmt, ap);
	va_end(ap);
	return;
}

/* Fatal error related to a system call.
 * Print a message and terminate. */

void
err_sys(const char *fmt, ...)
{
	va_list		ap;

	va_start(ap, fmt);
	err_doit(1, LOG_ERR, fmt, ap);
	va_end(ap);
	exit(1);
}

/* Fatal error related to a system call.
 * Print a message, dump core, and terminate. */

void
err_dump(const char *fmt, ...)
{
	va_list		ap;

	va_start(ap, fmt);
	err_doit(1, LOG_ERR, fmt, ap);
	va_end(ap);
	abort();		/* dump core and terminate */
	exit(1);		/* shouldn't get here */
}

/* Nonfatal error unrelated to a system call.
 * Print a message and return. */

void
err_msg(const char *fmt, ...)
{
	va_list		ap;

	va_start(ap, fmt);
	err_doit(0, LOG_INFO, fmt, ap);
	va_end(ap);
	return;
}

/* Fatal error unrelated to a system call.
 * Print a message and terminate. */

void
err_quit(const char *fmt, ...)
{
	va_list		ap;

	va_start(ap, fmt);
	err_doit(0, LOG_ERR, fmt, ap);
	va_end(ap);
	exit(1);
}

/* Print a message and return to caller.
 * Caller specifies "errnoflag" and "level". */

static void
err_doit(int errnoflag, int level, const char *fmt, va_list ap)
{
	int		errno_save, n;
	char	buf[MAXLINE];

	errno_save = errno;		/* value caller might want printed */
#ifdef	HAVE_VSNPRINTF
	vsnprintf(buf, sizeof(buf), fmt, ap);	/* this is safe */
#else
	vsprintf(buf, fmt, ap);					/* this is not safe */
#endif
	n = strlen(buf);
	if (errnoflag)
		snprintf(buf+n, sizeof(buf)-n, ": %s", strerror(errno_save));
	strcat(buf, "\n");

	if (daemon_proc) {
		syslog(level, buf);
	} else {
		fflush(stdout);		/* in case stdout and stderr are the same */
		fputs(buf, stderr);
		fflush(stderr);
	}
	return;
}
