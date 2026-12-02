// FUN_0207f7a4 - readable. matched: src/arm9/FUN_0207f7a4.c
/* Look up the periodic DoT tick interval for ailment_kind and level 1..5. */
#include <psz_status.h>

int StatusTimers_GetTickInterval(StatusTimers *timers, int ailment_kind, int level)
{
    if (level <= 0 || level > STATUS_LEVEL_MAX)
        return STATUS_TICK_DEFAULT_FX;
    if (ailment_kind < 0 || ailment_kind >= STATUS_AILMENT_COUNT)
        return STATUS_TICK_DEFAULT_FX;
    return g_StatusTickIntervalTable[ailment_kind][level - STATUS_LEVEL_MIN];
}
