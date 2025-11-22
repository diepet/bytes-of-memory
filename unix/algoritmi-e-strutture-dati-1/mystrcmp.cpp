#include <iostream.h>

int mystrcmp(char *s1, char *s2);

void main(void)
{
   cout << "\n" << mystrcmp("bat", "cat");
   cout << "\n" << mystrcmp("cat", "cat");
   cout << "\n" << mystrcmp("cat", "bat");
}

int mystrcmp(char *s1, char *s2)
{
    for(; *s1 && *s2 && *s1 == *s2; s1++, s2++);
    return (*s1 < *s2) ? -1 : ((*s1 == *s2) ? 0 : 1);
}