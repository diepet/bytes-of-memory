#include        "desc.h"

ssize_t
read_fd(int fd, void *ptr, size_t nbytes, int *recvfd)
{
        struct msghdr   msg;
        struct iovec    iov[1];
        ssize_t                 n;
        int                             newfd;

        union {
          struct cmsghdr        cm;
          char                  control[16];
        } control_un;
        struct cmsghdr  *cmptr;

        msg.msg_control = control_un.control;
        msg.msg_controllen = sizeof(control_un.control);

        msg.msg_name = NULL;
        msg.msg_namelen = 0;

        iov[0].iov_base = ptr;
        iov[0].iov_len = nbytes;
        msg.msg_iov = iov;
        msg.msg_iovlen = 1;

        if ( (n = recvmsg(fd, &msg, 0)) <= 0)
                return(n);

        if ( (cmptr = CMSG_FIRSTHDR(&msg)) != NULL) {

                if (cmptr->cmsg_level != SOL_SOCKET){
                        fprintf(stderr,"control level != SOL_SOCKET\n");
                        /* exit(-1);*/
                }

                if (cmptr->cmsg_type != SCM_RIGHTS){
                        fprintf(stderr,"control type != SCM_RIGHTS\n");
                        exit(-1);
                }

                *recvfd = *((int *) CMSG_DATA(cmptr));
        } else
                *recvfd = -1;           /* descriptor was not passed */

        return(n);
}
