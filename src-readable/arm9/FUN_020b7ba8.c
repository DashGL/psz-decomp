// FUN_020b7ba8 - readable. matched: src/arm9/FUN_020b7ba8.c
/* Return 1 if the target unit's kind tag falls within the trap range (52..54). */
#include <psz_engine_v2.h>

s32 TargetUnit_IsTrapType(TargetUnit *unit)
{
    TargetKindHolder **holder = unit->kind_ref;
    u32 offset_tag = ENG2_U32_SUB_WRAP((*holder)->kind_tag, TARGET_TRAP_BASE);

    if (offset_tag <= TARGET_TRAP_SPAN)
        return 1;
    return 0;
}
