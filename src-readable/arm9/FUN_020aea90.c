// FUN_020aea90 - readable. matched: src/arm9/FUN_020aea90.c
/* Construct a stage prop unit, reset its area coordinate, and allocate an enabled collider slot. */
#include <psz_ui_v3.h>

StagePropUnit *StagePropUnit_Ctor(StagePropUnit *unit)
{
    StagePropCollider *col;

    StagePropUnitBase_Ctor(unit);
    unit->vtable = g_StagePropUnitVtable;
    unit->collider = 0;
    StageAreaCoord_Reset(&unit->area_coord);
    unit->handle_id = -1;
    col = psz_new(STAGE_PROP_COL_BYTES);
    if (col)
        col = StageBannerSlot_Reset(col);
    unit->collider = col;
    if (col)
        col->enabled = 1;
    return unit;
}
