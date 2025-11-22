#ifndef __vect_int_h
#define __vect_int_h

#include <rpc/rpc.h>

#define PROG_NUM ((u_long) 30000001)
#define VERS_NUM ((u_long) 1)

#define SEND ((u_long) 3)
#define GET ((u_long) 4)

typedef struct vect_int {
  u_int size;
  int *vip;
} vect_int;

void print_vect_int(vect_int *vp);
int xdr_vect_int(XDR *x, vect_int *vp);

#endif
