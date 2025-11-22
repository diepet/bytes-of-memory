#include "list.h"

service *SearchService(list *listsvc, u_long n_svc);
so_type *MakeSharedObjectType(char *path_so, char *file_so);
int CheckFileSO(char *path_so, char *file_so);
void GetFile(char *path_so, char *file_so,  file_t *out);
