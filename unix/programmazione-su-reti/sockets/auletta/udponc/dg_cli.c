/* esempio client server con udp concorrente */
#include        "basic.h"
#include        "increment.h"



void
dg_cli(FILE *fp, int sockfd, const struct sockaddr *pservaddr, socklen_t servlen, int x)
{
/* fp è il descrittore del file da cui prendere l'input. */
/* p_servaddr punta alla struct sockaddr contenente l'indirizzo del server. */
/* servlen contiene la lunghezza della struct sockaddr. */

        int             n;
        char            sendline[MAXLINE], recvline[MAXLINE + 1];
        socklen_t       len;
        struct sockaddr *preply_addr;
        char            buff[MAXLINE];

        preply_addr = (struct sockaddr *) malloc(servlen);

        sendto(sockfd, RICHIESTA, strlen(RICHIESTA), 0, pservaddr, servlen);
        len = servlen;
        if( (n = recvfrom(sockfd, recvline, MAXLINE, 0, preply_addr, &len)) < 0 )
		err_sys("recvfrom error");

        if (memcmp(recvline, VABENE, strlen(VABENE))){  
                fprintf(stderr, "Server occupato\n");
                exit(-1);
        }

        sprintf(buff,"%d\0", x);
        sendto(sockfd, buff, strlen(buff), 0, preply_addr, len);
        if( (n = recvfrom(sockfd, recvline, MAXLINE-1, 0, preply_addr, &len)) < 0 )
		err_sys("recvfrom error");
        recvline[n] = '\n';     
        recvline[n+1] = 0;      
        fputs(recvline, stdout);

}
