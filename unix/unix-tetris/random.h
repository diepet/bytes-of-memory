#include <stdlib.h>
#include <time.h>

inline void Randomize(void) { srand((int) time(0)); }

inline int GetRandom(int low, int high)
{
   return rand() % (high - low + 1) + low;
}
