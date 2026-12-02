// FUN_0207f51c - readable. matched: src/arm9/FUN_0207f51c.c
/* Clear only the active ailment slot on a StatusTimers instance. */
#include <psz_status.h>

StatusAilment *StatusTimers_ClearAilment(StatusTimers *timers)
{
    return StatusAilment_Reset(&timers->ailment);
}
