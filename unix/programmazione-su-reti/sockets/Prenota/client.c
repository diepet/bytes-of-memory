#include	"basic.h"
#include	"prenota.h"

void
str_cli(FILE *fp, int sockfd);

int
main(int argc, char **argv)
{
	int			sockfd, n;
	struct sockaddr_in	servaddr;

	if (argc != 2)
		err_quit("usage: %s <IPaddress>", argv[0]);

	if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
		err_sys("socket error");

	bzero(&servaddr, sizeof(servaddr));
	servaddr.sin_family = AF_INET;
	servaddr.sin_port   = htons(PORT);	/* echo server */
	if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0)
		err_quit("inet_pton error for %s", argv[1]);

	if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0)
		err_sys("connect error");

        str_cli(stdin, sockfd);	/* svolge tutto il lavoro del client */

	exit(0);
}

void
str_cli(FILE *fp, int sockfd)
{
        int	maxfdl, stdineof;
	fd_set  rset;
	char	sendline[MAXLINE], recvline[MAXLINE];
	int	n;

	printf("Inserisci le matricole degli studenti di cui vuoi conoscere la data d'esame: (es:56-100123)\n");
        FD_ZERO(&rset);
        for( ; ; ) {

            FD_SET(fileno(fp), &rset);
	    FD_SET(sockfd, &rset);
            maxfdl = MAX(fileno(fp), sockfd) + 1;
	    if( select(maxfdl, &rset, NULL, NULL, NULL) < 0 )
		err_sys("select error");

            if( FD_ISSET(sockfd, &rset) ) {
	        if ( (n = readline(sockfd, recvline, MAXLINE)) < 0) {
                     if( errno == EPIPE ) {
                         printf("str_cli: server terminated prematurely\n");
                         break;
                     }
                     else
		         err_sys("readline error");
                }
		if (n == 0) {
		    if( stdineof == 1 )
			return;
                    else {
		        fprintf(stderr, "str_cli: server terminated prematurely");
			exit(-1);
		    }
		}

		fputs(recvline, stdout);
            }

            if( FD_ISSET(fileno(fp), &rset) ) {
	        if( fgets(sendline, MAXLINE, fp) == NULL) {
                    stdineof = 1;
                    shutdown(sockfd, 1);
		    FD_CLR(fileno(fp), &rset);
		    continue;
                }

	        if( (writen(sockfd, sendline, strlen(sendline))) < 0)
		    err_sys("write error");
	    }
        }
}







