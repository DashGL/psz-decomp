// FUN_0207f418 - readable. matched: src/arm9/FUN_0207f418.c
/* Reset an AreaCoord to the unset (-1, -1, -1, 0) sentinel state. */
#include <psz_status.h>

void AreaCoord_Reset(AreaCoordVol *coord)
{
    coord->is_field = -1;
    coord->sub_zone = -1;
    coord->block_idx = -1;
    coord->_pad03 = 0;
}
