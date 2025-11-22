#ifndef __UNIVERSAL_RPC
#define __UNIVERSAL_RPC

#include <stdio.h>
#include <rpc/rpc.h>
#include "service_t.h"
#include "shared_obj_t.h"
#include "d_type.h"
#include "list.h"

#define SERVER_PROG ((u_long) 4000004)
#define SERVER_VERS ((u_long) 2)

#define LIST_SERVICES  ((u_long) 1)

#ifdef DEBUG
	#define dprintf(x,y) fprintf(stderr,x,y)
#else
	#define dprintf(x,y)  
#endif // DEBUG

#endif // __UNIVERSAL_RPC
