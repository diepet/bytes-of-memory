#include	"basic.h"
#include	"increment.h"

void
dg_incr(int sockfd, struct sockaddr *p_cliaddr, socklen_t clilen)
{
	int		n;
	socklen_t	len;
	char		mesg[MAXLINE];
	struct sockaddr_in servaddr;

        for( ; ; ) {

		len = clilen;
		if( (n = recvfrom(sockfd, mesg, MAXLINE, 0, p_cliaddr, &len)) < 0)
			err_sys("recvfrom error");

		if( fork() == 0 ) {
			int x;

			close(sockfd);

			if( (sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0 )
				err_sys("socket error");
			bzero(&servaddr, sizeof(servaddr));
			servaddr.sin_family      = AF_INET;
			servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
			servaddr.sin_port        = htons(0);
			if( bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0)
				err_sys("bind error");
			sendto(sockfd, VABENE, sizeof(VABENE), 0, p_cliaddr, len);
			if( (n = recvfrom(sockfd, mesg, MAXLINE, 0, p_cliaddr, &len)) < 0 )
				err_sys("recvfrom error");
			mesg[n] = 0;
			fprintf(stderr, "intero da incrementare %s\n", mesg); 
			x = atoi(mesg) + 1;
			sprintf(mesg, "%d", x);
			fprintf(stderr, "intero spedito %s\n", mesg);
			sendto(sockfd, mesg, strlen(mesg), 0, p_cliaddr, len);
			close(sockfd);
			exit(1);
		}
	}
}
