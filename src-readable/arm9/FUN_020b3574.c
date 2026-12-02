// FUN_020b3574 - readable. matched: src/arm9/FUN_020b3574.c
/* Destroy the stage debris unit's owned banner object, then release the unit allocation. */
#include <psz_ui_v3.h>

StageDebrisUnit *StageDebrisUnit_Delete(StageDebrisUnit *unit)
{
    void *banner;

    unit->vtable = g_StageDebrisUnitVtable;
    banner = unit->banner;
    if (banner) {
        UIV3_DELETE_WITH_DTOR(banner, StageBanner_DtorWrapper);
        unit->banner = 0;
    }
    psz_delete(unit);
    return unit;
}
