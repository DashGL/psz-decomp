// FUN_020b7bbc - readable. matched: src/arm9/FUN_020b7bbc.c
/* Return 1 if bit 4 (0x10) is set in the target unit's status_flags. */
#include <psz_engine_v2.h>

s32 TargetUnit_HasFlag16(TargetUnit *unit)
{
    if (unit->status_flags & TARGET_FLAG_BIT16)
        return 1;
    return 0;
}
