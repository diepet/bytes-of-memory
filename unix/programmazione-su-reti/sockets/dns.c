#include "myfunc.h"

int main(int argc, char *argv[])
{
    struct hostent *ht;
    struct servent *st;
    int i;
    char **p;
    char address[32];

    if(argc != 3)
	err_quit("Prova DNS: <%s> <host name> <port number>", argv[0]);

    if((ht = gethostbyname(argv[1])) == NULL)
	err_quit("Gethostbyname error: %s: %s", argv[1], hstrerror(h_errno));

    printf("\nOfficial name of host:%s\n", ht->h_name);
    printf("Aliases name:");
    p = ht->h_aliases;
    while(*p != 0)
	printf("%s ", *p++);
    printf("\n");

    if(ht->h_addrtype == AF_INET) printf("Type address: IPv4\n");
    else printf("Type address: IPv4\n");

    printf("Addresses Length:%d\n", ht->h_length);
    printf("Addresses:");
    p = ht->h_addr_list;
    while(*p != 0)
	printf("%s ", inet_ntop(AF_INET, *p++, address, 32));
    printf("\n\n");

    if((st = getservbyport(htons(atoi(argv[2])), "tcp")) == NULL)
	err_quit("Getservbyport error: %d\n\n", i);
    
    printf("Official name of service:%s\n", st->s_name);
    printf("Aliases name:");
    p = st->s_aliases;
    while(*p != 0)
	printf("%s ", *p++);
    printf("\n");
    printf("Port number:%d\n", ntohs(st->s_port));
    printf("Protocol to use:%s\n", st->s_proto);
    printf("\n");
}









