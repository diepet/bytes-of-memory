#include "service_t.h"

char _my_description[] = "Counter Handler";
service_t _my_services[] = {
    22, "g", "get_counter", "d_void.so", "d_long.so", 
    "Get counter valuer", "void", "long",

    21, "d", "decrement", "d_long.so", "d_long.so", 
    "Decrement counter", "long", "long",


    20, "i", "increment", "d_long.so", "d_long.so", 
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
