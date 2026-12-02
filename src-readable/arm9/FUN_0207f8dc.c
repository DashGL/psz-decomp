// FUN_0207f8dc - readable. matched: src/arm9/FUN_0207f8dc.c
/* Return the fixed-point stat multiplier for buff_slot (buff > 0, debuff < 0, else 1.0). */
#include <psz_status.h>

int StatusTimers_GetBuffScale(StatusTimers *timers, int buff_slot)
{
    int lvl = timers->buffs[buff_slot].level;

    if (lvl > 0)
        return g_StatusBuffScaleTable[buff_slot][lvl - STATUS_LEVEL_MIN];
    if (lvl < 0) {
        if (lvl < 0)
            lvl = -lvl;
        return g_StatusDebuffScaleTable[buff_slot][lvl - STATUS_LEVEL_MIN];
    }
    return STATUS_SCALE_ONE_FX;
}
