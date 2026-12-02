// FUN_0207f40c - readable. matched: src/arm9/FUN_0207f40c.c
/* Initialize an AreaCoord from explicit field, sub-zone, and block indices. */
#include <psz_status.h>

AreaCoord *AreaCoord_Init(AreaCoord *coord, u32 is_field, u32 sub_zone, u32 block_idx)
{
    coord->is_field = is_field;
    coord->sub_zone = sub_zone;
    coord->block_idx = block_idx;
    coord->_pad03 = 0;
    return coord;
}
