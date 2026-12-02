// FUN_0207f4b4 - readable. matched: src/arm9/FUN_0207f4b4.c
/* Return non-zero when all three AreaCoord components are non-negative. */
#include <psz_status.h>

int AreaCoord_IsValid(const AreaCoord *coord)
{
    return coord->is_field >= 0 && coord->sub_zone >= 0 && coord->block_idx >= 0;
}
