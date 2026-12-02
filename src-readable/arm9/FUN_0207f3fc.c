// FUN_0207f3fc - readable. matched: src/arm9/FUN_0207f3fc.c
/* Construct an AreaCoord in the unset (-1, -1, -1, 0) state. */
#include <psz_status.h>

void AreaCoord_Ctor(AreaCoordVol *coord)
{
    coord->is_field = -1;
    coord->sub_zone = -1;
    coord->block_idx = -1;
    coord->_pad03 = 0;
}
