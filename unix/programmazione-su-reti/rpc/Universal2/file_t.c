#include <fcntl.h>
#include <unistd.h>
#include "file_t.h"

int MakeFileType(char *path, char *file, file_t *out)
{
    char filename[MAXFILENAME];
    int fd;

    sprintf(filename, "%s%s", path, file);

    if((fd = open(filename, O_RDONLY)) == -1) {
	out->size = 0;
	if(!(out->content = (char *) malloc(sizeof(char)))) {
	    fprintf(stderr, "malloc error in MakeFileType\n");
	    exit(1);
	}
	out->content[0] = '\0';
	return 0;
    } else {	
	out->size = lseek(fd, 0, SEEK_END);
	lseek(fd, 0, SEEK_SET);
	if(!(out->content = malloc(out->size * sizeof(char)))) {
	    fprintf(stderr, "malloc error in MakeFileType\n");
	    exit(1);
	}
	if(read(fd, out->content, out->size) != out->size) {
	    fprintf(stderr, "read error in MakeFileType\n");
	    exit(1);
	}
	close(fd);
	return 1;
    }
}

int xdr_file_t(XDR *x, file_t *fp)
{
    if(!xdr_u_int(x, &fp->size))
	return 0;

    if(!xdr_bytes(x, &fp->content, &fp->size, 10000000))
	return 0;

    return 1;
}

int FileExists(char *path, char *name)
{
    char filename[MAXFILENAME];

    sprintf(filename, "%s%s", path, name);

    return !access(filename, F_OK);
}
