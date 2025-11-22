#include	"basic.h"
#include	"echo.h"
#include	"sigio.h"

void
dg_echo(int sockfd_arg, struct sockaddr *pcliaddr, socklen_t clilen_arg)
{
	int		i;
	const int	on = 1;
	sigset_t	zeromask, newmask, oldmask;

	sockfd = sockfd_arg;
	clilen = clilen_arg;

	for (i = 0; i < QSIZE; i++) {	/* init queue of buffers */
		dg[i].dg_data = malloc(MAXDG);
		dg[i].dg_sa = malloc(clilen);
		dg[i].dg_salen = clilen;
	}
	iget = iput = nqueue = 0;

	signal(SIGHUP, sig_hup);
	signal(SIGIO, sig_io);
	fcntl(sockfd, F_SETOWN, getpid());
	ioctl(sockfd, FIOASYNC, &on);
	ioctl(sockfd, FIONBIO, &on);

	sigemptyset(&zeromask);		/* init three signal sets */
	sigemptyset(&oldmask);
	sigemptyset(&newmask);
	sigaddset(&newmask, SIGIO);	/* the signal we want to block */

	sigprocmask(SIG_BLOCK, &newmask, &oldmask);
	for ( ; ; ) {
	    while (nqueue == 0)
		sigsuspend(&zeromask);	/* wait for a datagram to process */

	    sigprocmask(SIG_SETMASK, &oldmask, NULL); /* unblock SIGIO */

            sendto(sockfd, dg[iget].dg_data, dg[iget].dg_len, 0,
			   dg[iget].dg_sa, dg[iget].dg_salen);

	    if (++iget >= QSIZE)
		iget = 0;

	    sigprocmask(SIG_BLOCK, &newmask, &oldmask); /* block SIGIO */
	    nqueue--;
	}
}

