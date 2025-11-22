#include <signal.h>
#include <sys/wait.h>
#include "sig_handler.h"

void
gestisci_zombie (int segnale)
{

        int status;
        int pid;

        while((pid = waitpid(-1, &status, WNOHANG)) > 0)
           printf("child %d terminato\n", pid);

        return;

}
                
