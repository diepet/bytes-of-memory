#include <stdlib.h>
#include <time.h>

// Setta il generatore di numeri casuali in base al clock di sistema
inline void Randomize(void) { srand((int) time(0)); }

// Restituisce un valore intero casuale compreso fra low ed high
inline int GetRandom(int low, int high)
{
   return rand() % (high - low + 1) + low;
}
