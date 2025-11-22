#ifndef __FILE_T_H
#define __FILE_T_H

#include <rpc/rpc.h>

#define MAXFILENAME 256

typedef struct file_t {
    u_int size;
    char *content;
} file_t;

int MakeFileType(char *path, char *file, file_t *out);
int xdr_file_t(XDR *x, file_t *fp);

int FileExists(char *path_so, char *file_so);

#endif //FILE_T_H
