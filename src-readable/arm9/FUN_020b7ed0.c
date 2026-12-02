// FUN_020b7ed0 - readable. matched: src/arm9/FUN_020b7ed0.c
/* Return whether an active target unit's embedded sub-object kind equals expected_kind. */
#include <psz_engine_v2.h>

s32 TargetUnit_MatchesSubKind(TargetUnit *unit, s32 expected_kind)
{
    if (unit && !Actor_IsInactive(unit)) {
        u8 *sub_ptr = unit->sub_info;
        if (sub_ptr)
            return ActorSub_GetKind(sub_ptr) == expected_kind;
    }
    return 0;
}
