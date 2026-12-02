// FUN_0207f47c - readable. matched: src/arm9/FUN_0207f47c.c
/* Copy a raw AreaCoord triple into a temporary and test full equality with coord. */
#include <psz_status.h>

int AreaCoord_EqualsRaw(AreaCoord *coord, const AreaCoord *raw_coord)
{
    AreaCoord copy;

    AreaCoord_Init(&copy, raw_coord->is_field, raw_coord->sub_zone, raw_coord->block_idx);
    if (AreaCoord_EqualsBlock(coord, &copy) && copy.block_idx == coord->block_idx)
        return 1;
    return 0;
}
