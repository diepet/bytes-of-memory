#include "vect_int.h"

void print_vect_int(vect_int *vp)
{
    int i;

    for(i=0; i<vp->size; i++)
      printf("%d ", vp->vip[i]);
    printf("\n");
}

int xdr_vect_int(XDR *x, vect_int *vp)
{
    if(!xdr_u_int(x, &vp->size))
	return 0;

    if(!vp->vip) 
	if(!(vp->vip = (int *) malloc((vp->size) * sizeof(int)))) {
	    fprintf(stderr, "malloc error in xdr_vect_int\n");
	    exit(-1);
	}

    if(!xdr_vector(x, (char *) vp->vip, vp->size, sizeof(int), 
		   (xdrproc_t) xdr_int))
	return 0;

    return 1;
}
