// FUN_020cf550 - readable. matched: src/arm9/FUN_020cf550.c
/* Compare two GPI profile IDs by signed/unsigned difference for hash table ordering. */
#include "psz_upper_v1.h"

u32 Gpi_CompareProfileId(const u32 *lhs, const u32 *rhs)
{
    return *lhs - *rhs;
}
