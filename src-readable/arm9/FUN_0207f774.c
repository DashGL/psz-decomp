// FUN_0207f774 - readable. matched: src/arm9/FUN_0207f774.c
/* Look up the fixed-point freeze scale factor for level 1..5, defaulting to 1.0. */
#include <psz_status.h>

u32 StatusTimers_GetFreezeScale(int ailment_kind, int level)
{
    if (ailment_kind == STATUS_AILMENT_FREEZE) {
        int col = level - STATUS_LEVEL_MIN;

        if (col >= 0 && col < STATUS_LEVEL_MAX)
            return g_StatusEffectScaleTable[ailment_kind][col];
    }
    return STATUS_SCALE_ONE_FX;
}
