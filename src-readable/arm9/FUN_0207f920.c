// FUN_0207f920 - readable. matched: src/arm9/FUN_0207f920.c
/* Return the slow movement speed multiplier (0.8x) when Slow is active, else 1.0x. */
#include <psz_status.h>

u32 StatusTimers_GetSlowScale(StatusTimers *timers)
{
    if (timers->ailment.type == STATUS_AILMENT_SLOW)
        return STATUS_SCALE_SLOW_FX;
    return STATUS_SCALE_ONE_FX;
}
