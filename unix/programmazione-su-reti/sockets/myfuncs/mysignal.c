#include "myfunc.h"

void SigChildAccept(int signo)
{
    wait(NULL);
}
