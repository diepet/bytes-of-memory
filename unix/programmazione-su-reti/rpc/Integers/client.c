#include <stdio.h>
#include <rpc/rpc.h>
#include "vect_int.h"

main(int argc, char **argv)
{
  int stat;
  
  if (argc != 3) {	
    fprintf(stderr,"usage: %s hostname [r|w]\n", argv[0]);
		exit(-1);
  }
  
  if (argv[2][0] == 'w') {
    int arr[] = { 3, 6, 9, 12, -1 };
    vect_int vi = { 5, arr };

    printf("Vettore da spedire:\n");
    print_vect_int(&vi);

    stat=callrpc(argv[1], PROG_NUM, VERS_NUM, SEND,
		 (xdrproc_t) xdr_vect_int, (char *) &vi,
		 (xdrproc_t) xdr_void, NULL);

    if (stat<0) {
      clnt_perrno(stat);
      exit(1);
    }

    printf ("Vettore spedito!\n");

    exit(0);
  } else {
    vect_int vi = { 0, NULL };
    
    stat=callrpc(argv[1], PROG_NUM, VERS_NUM, GET,
		 (xdrproc_t) xdr_void, NULL,
		 (xdrproc_t) xdr_vect_int, (char *) &vi);

    if (stat<0) {
      clnt_perrno(stat);
      exit(1);
    }
    
    printf("Vettore ricevuto:\n");
    print_vect_int(&vi);
  }

  exit(0);
}




