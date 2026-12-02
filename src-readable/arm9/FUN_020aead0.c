// FUN_020aead0 - readable. matched: src/arm9/FUN_020aead0.c
/* Release the stage prop unit's owned collider and destroy its base without freeing the unit. */
#include <psz_ui_v3.h>

void *StagePropUnit_Dtor(void *raw_unit)
{
    StagePropUnit *unit = raw_unit;
    void *col;

    unit->vtable = g_StagePropUnitVtable;
    col = unit->collider;
    if (col) {
        UIV3_DELETE_WITH_DTOR(col, StageBanner_DtorWrapper);
        unit->collider = 0;
    }
    StagePropUnitBase_Dtor(unit);
    return unit;
}
