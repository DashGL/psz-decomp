// FUN_020aeb00 - readable. matched: src/arm9/FUN_020aeb00.c
/* Release the stage prop unit's owned collider, destroy its base, and free the unit allocation. */
#include <psz_ui_v3.h>

StagePropUnit *StagePropUnit_Delete(StagePropUnit *unit)
{
    void *col;

    unit->vtable = g_StagePropUnitVtable;
    col = unit->collider;
    if (col) {
        UIV3_DELETE_WITH_DTOR(col, StageBanner_DtorWrapper);
        unit->collider = 0;
    }
    StagePropUnitBase_Dtor(unit);
    psz_delete(unit);
    return unit;
}
