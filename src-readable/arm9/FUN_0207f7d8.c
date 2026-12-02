// FUN_0207f7d8 - readable. matched: src/arm9/FUN_0207f7d8.c
/* Look up the base duration for ailment_kind and level 1..5, or 0 if out of range. */
#include <psz_status.h>

u32 StatusTimers_GetAilmentDuration(StatusTimers *timers, int ailment_kind, int level)
{
    if (level <= 0 || level > STATUS_LEVEL_MAX)
        return 0;
    if (ailment_kind < 0 || ailment_kind >= STATUS_AILMENT_COUNT)
        return 0;
    return g_StatusAilmentDurTable[ailment_kind][level - STATUS_LEVEL_MIN];
}
