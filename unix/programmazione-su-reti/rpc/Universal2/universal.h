#ifndef __UNIVERSAL_RPC
#define __UNIVERSAL_RPC

#include <stdio.h>
#include <rpc/rpc.h>
#include "service_t.h"
#include "shared_obj_t.h"
#include "add_reply_t.h"
#include "add_services_t.h"
#include "file_t.h"
#include "get_reply_t.h"
#include "send_so_t.h"
#include "send_so_reply_t.h"
#include "rmv_services_t.h"
#include "passwords_t.h"
#include "d_type.h"
#include "list.h"

#define UNIV_PROG ((u_long) 4000004)
#define UNIV_VERS ((u_long) 2)

#define LIST_SERVICES  ((u_long) 1)
#define ADD_SERVICES   ((u_long) 2)
#define REMOVE_SERVICE ((u_long) 3)
#define CHANGE_PASSWD  ((u_long) 4)
#define GET_SO         ((u_long) 5)
#define SEND_SO        ((u_long) 6)

#define MAXMSGREPLY 128

#ifdef DEBUG
	#define dprintf(x,y) fprintf(stderr,x,y)
#else
	#define dprintf(x,y)  
#endif // DEBUG

#endif // __UNIVERSAL_RPC
