// FUN_0207f770 - readable. matched: src/arm9/FUN_0207f770.c
/* Return the active ailment type id from a StatusTimers instance. */
#include <psz_status.h>

int StatusTimers_GetAilmentType(StatusTimers *timers)
{
    return timers->ailment.type;
}
