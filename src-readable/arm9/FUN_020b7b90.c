// FUN_020b7b90 - readable. matched: src/arm9/FUN_020b7b90.c
/* Return 1 if the target unit's kind tag falls within the boss range (61..68). */
#include <psz_engine_v2.h>

s32 TargetUnit_IsBossType(TargetUnit *unit)
{
    TargetKindHolder **holder = unit->kind_ref;
    s32 tag = (*holder)->kind_tag;

    if (tag >= TARGET_BOSS_MIN && tag <= TARGET_BOSS_MAX)
        return 1;
    return 0;
}
