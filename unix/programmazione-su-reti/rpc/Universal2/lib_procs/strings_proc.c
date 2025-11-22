#include "service_t.h"

char _my_description[] = "Counter Handler";
bool_t _my_so_is_closable = 0;
service_t _my_services[] = {
    41, "echo", "d_string.so", "d_string.so", 
    "Echo", "string", "string",

    40, "reverse", "d_string.so", "d_string.so", 
    "Reverse", "string", "string",

    0, NULL, NULL, NULL, NULL, NULL, NULL    
};

char *echo(char *pps)
{
    char *ps = (*(char **)pps);
    int len = strlen(ps);
    char **p_echo_s = (char **) malloc(sizeof(char **));
    char *echo_s = (char *) malloc((len + 1) * sizeof(char *));

    if(!p_echo_s || !echo_s) {
	fprintf(stderr, "malloc error in echo\n");
	exit(1);
    }
    
    *p_echo_s = echo_s;
    strcpy(echo_s, ps);

    return (char *) p_echo_s;
}

char *reverse(char *pps)
{
    char *ps = (*(char **)pps);
    int len = strlen(ps);
    char **p_rev_s = (char **) malloc(sizeof(char **));
    char *rev_s = (char *) malloc((len + 1) * sizeof(char *));
    int i;

    if(!p_rev_s || !rev_s) {
	fprintf(stderr, "malloc error in echo\n");
	exit(1);
    }
    
    *p_rev_s = rev_s;
    for(i=0; i<len; i++)
	rev_s[i] = ps[len - i - 1];
    rev_s[len] = '\0';

    return (char *) p_rev_s;
}

