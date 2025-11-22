#include        "basic.h"
#include        "desc.h"

int my_open(const char *, int);

int
main(int argc, char **argv)
{
        int             fd, n;
        char    buff[BUFFSIZE];

        if (argc != 2){
                fprintf(stderr,"usage: %s <pathname>\n", argv[0] );
                exit(-1);
        }

        if ( (fd = my_open(argv[1], O_RDONLY)) < 0){
                fprintf(stderr,"cannot open %s\n", argv[1] );
                exit(-1);
        }

        while ( (n = read(fd, buff, BUFFSIZE)) > 0)
                write(fileno(stdout), buff, n);

        exit(0);
}
