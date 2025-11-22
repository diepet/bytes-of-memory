/* RPC 
	high level example
	double counter 		*/



#define RCOUNTERPROG ((u_long) 1000002)
#define RCOUNTERVERS ((u_long) 1)

#define RCOUNTERPROC_NUM ((u_long) 1)
#define RESETCOUNTERPROC_NUM ((u_long) 2)


typedef struct _duecounter {
	unsigned long primo;
	unsigned long secondo;
} duecounter;

int xdr_duecounter(XDR *, duecounter *);
int xdr_duechar(XDR *, char *);
