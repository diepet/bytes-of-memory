#include "service_t.h"

char _my_description[] = "Counter Handler";
bool_t _my_so_is_closable = 0;
service_t _my_services[] = {
    22, "get_counter", "d_void.so", "d_long.so", 
    "Get counter valuer", "void", "long",

    21, "decrement", "d_long.so", "d_long.so", 
    "Decrement counter", "long", "long",


    20, "increment", "d_long.so", "d_long.so", 
    "Increment counter", "long", "long",

    0, NULL, NULL, NULL, NULL, NULL, NULL    
};

static long counter = 0;

char *increment(char *n)
{
    counter += *((long *) n);
    return (char *) &counter;
}

char *decrement(char *n)
{
    counter -= *((long *) n);
    return (char *) &counter;
}

char *get_counter(char *n)
{
    return (char *) &counter;
}
