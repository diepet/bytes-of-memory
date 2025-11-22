static int		sockfd;

#define	QSIZE	   8		/* size of input queue */
#define	MAXDG	4096		/* maximum datagram size */

typedef struct {
  void		*dg_data;	/* ptr to actual datagram */
  size_t	dg_len;		/* length of datagram */
  struct sockaddr  *dg_sa;	/* ptr to sockaddr{} w/client's address */
  socklen_t	dg_salen;	/* length of sockaddr{} */
} DG;

static DG	dg[QSIZE];		/* the queue of datagrams to process */
static long	cntread[QSIZE+1];	/* diagnostic counter */

static int	iget;		/* next one for main loop to process */
static int	iput;		/* next one for signal handler to read into */
static int	nqueue;		/* #on queue for main loop to process */
static socklen_t clilen;	/* max length of sockaddr{} */

static void	sig_io(int);
static void	sig_hup(int);

static void
sig_io(int signo)
{
	ssize_t		len;
	int		nread;
	DG		*ptr;

	for (nread = 0; ; ) {
		if (nqueue >= QSIZE)
			err_quit("receive overflow");

		ptr = &dg[iput];
		ptr->dg_salen = clilen;
		len = recvfrom(sockfd, ptr->dg_data, MAXDG, 0,
					   ptr->dg_sa, &ptr->dg_salen);
		if (len < 0) {
			if (errno == EWOULDBLOCK)
				break;		/* all done; no more queued to read */
			else
				err_sys("recvfrom error");
		}
		ptr->dg_len = len;

		nread++;
		nqueue++;
		if (++iput >= QSIZE)
			iput = 0;

	}
	cntread[nread]++;		/* histogram of #datagrams read per signal */
}

static void
sig_hup(int signo)
{
	int		i;

	for (i = 0; i <= QSIZE; i++)
		printf("cntread[%d] = %ld\n", i, cntread[i]);
}
