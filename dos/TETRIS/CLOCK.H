#include <time.h>

typedef clock_t Clock;

// Restituisce un istante di clock
inline Clock GetClock(void) { return clock(); }

// Restituisce il tempo trascorso in secondi fra due istanti di clock
inline double GetTimeBetween(Clock start, Clock end)
{
   return (end - start) / CLK_TCK;
}