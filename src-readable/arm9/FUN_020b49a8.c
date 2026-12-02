// FUN_020b49a8 - readable. matched: src/arm9/FUN_020b49a8.c
/* Initialize a zone coordinate record with zero flags, zero position, invalid handle, and reset coord. */
#include <psz_ui_v3.h>

ZoneCoordRec *ZoneCoordRec_Ctor(ZoneCoordRec *rec)
{
    rec->flags = 0;
    rec->position = g_ZeroVecFx32;
    rec->handle_id = -1;
    rec->state = 0;
    AreaCoord_Ctor(rec->area_coord);
    AreaCoord_Reset(rec->area_coord);
    return rec;
}
