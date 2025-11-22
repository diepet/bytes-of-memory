#include <string.h>
#include "zodiac.h"

t_segno NumeroSegno(char *segno)
{
    t_segno i;

    for(i=ARIETE; i<=PESCI; i++)
	if(!strcasecmp(segno, files_zodiac[i])) return i;
    return (t_segno) -1;
}

const char *FileSegno(char *segno)
{
    t_segno s = NumeroSegno(segno);
    
    if(s != -1) return files_zodiac[s];
    else return NULL;
}
