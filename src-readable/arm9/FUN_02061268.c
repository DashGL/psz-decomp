// FUN_02061268 - readable. matched: src/arm9/FUN_02061268.c
/* Return the maximum of two unsigned 32-bit values. */
#include "psz_nitro_arm_v3.h"

u32 MBi_MaxU32(u32 lhs, u32 rhs)
{
    if (rhs <= lhs)
        rhs = lhs;
    return rhs;
}
