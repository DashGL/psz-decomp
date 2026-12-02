// FUN_020302dc - readable. matched: src/arm9/FUN_020302dc.c
/* Reset a 3-byte stage area coordinate record to (0, -1, 0) and return it. */
#include <psz_stage_col.h>

StageAreaCoordRaw *StageAreaCoord_Reset(StageAreaCoordRaw *coord)
{
    coord->zone = 0;
    coord->sub_zone = STAGE_AREA_COORD_UNSET;
    coord->room_idx = 0;
    return coord;
}
