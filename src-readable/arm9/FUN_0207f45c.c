// FUN_0207f45c - readable. matched: src/arm9/FUN_0207f45c.c
/* Return 1 if lhs and rhs are valid and equal across all three coordinates. */
#include <psz_status.h>

s32 AreaCoord_Equals(AreaCoord *lhs, AreaCoord *rhs)
{
    if (AreaCoord_EqualsBlock(lhs, rhs) && rhs->block_idx == lhs->block_idx)
        return 1;
    return 0;
}
