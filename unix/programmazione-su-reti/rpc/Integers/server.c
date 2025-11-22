#include <stdio.h>
#include <rpc/rpc.h>
#include "vect_int.h"

static int *p;

// void *
char *send_vect_int(vect_int *rcved_vi);
// vect_int *
char *get_vect_int(void *p);

static int _get_len_vect_int(int *vp);

int main(void)
{
	
	int res;
	
	res=registerrpc(PROG_NUM, VERS_NUM, SEND, send_vect_int, 
			xdr_vect_int, xdr_void);

	res=registerrpc(PROG_NUM, VERS_NUM, GET, get_vect_int, 
			xdr_void, xdr_vect_int);

	svc_run();
	fprintf(stderr,"Error: svc_run returned\n");
	exit(1);
}

// void *
char *send_vect_int(vect_int *rcved_vi)
{
  if(p) free(p);
  p = rcved_vi->vip;

  print_vect_int(rcved_vi);

  return NULL;
}

// vect_int *
char *get_vect_int(void *p)
{
  static vect_int stored_vi;

  printf("SIZE:%d\n", stored_vi.size = _get_len_vect_int(p));
  stored_vi.vip = p;

  print_vect_int(&stored_vi);

  return (char *) &stored_vi;
}

static int _get_len_vect_int(int *vp)
{
  int i;

  for(i=0; vp[i] != -1; i++);

  return i;
}
