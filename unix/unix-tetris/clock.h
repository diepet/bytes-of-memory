#include <time.h>

typedef clock_t Clock;

inline Clock GetClock(void) { return clock(); }
inline double GetTimeBetween(Clock start, Clock end)
{
   return (end - start) / CLK_TCK;
}