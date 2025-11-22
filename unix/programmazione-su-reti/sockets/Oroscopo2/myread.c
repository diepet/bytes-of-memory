#include "basic.h"

ssize_t myread(int fd, void *buf, size_t count)
{
    int val = fcntl(fd, F_GETFL, 0);
    ssize_t nleft = count, n;

    fcntl(fd, F_SETFL, val | O_NONBLOCK);
    while(nleft > 0) {
	if((n = read(fd, buf + (count - nleft), nleft)) > 0)
	    nleft -= n;
	else if(n == 0 || (n == -1 && errno == EWOULDBLOCK)) { 
	    fcntl(fd, F_SETFL, val);
	    return count - nleft;
	} else if(n == -1 && errno != EWOULDBLOCK) {
	    fcntl(fd, F_SETFL, val);
	    return -1;	
	}
    }
    fcntl(fd, F_SETFL, val);
    return count - nleft;
}
