// FUN_0207f4ec - readable. matched: src/arm9/FUN_0207f4ec.c
/* Construct a StatusTimers instance for owner_id and reset all ailment/buff slots. */
#include <psz_status.h>

StatusTimers *StatusTimers_Ctor(StatusTimers *timers, u32 owner_id)
{
    timers->owner_id = owner_id;
    StatusTimers_Reset(timers);
    return timers;
}
