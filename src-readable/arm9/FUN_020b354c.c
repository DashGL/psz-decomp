// FUN_020b354c - readable. matched: src/arm9/FUN_020b354c.c
/* Destroy the stage debris unit's owned banner object without freeing the unit itself. */
#include <psz_ui_v3.h>

void *StageDebrisUnit_Dtor(void *raw_unit)
{
    StageDebrisUnit *unit = raw_unit;
    void *banner;

    unit->vtable = g_StageDebrisUnitVtable;
    banner = unit->banner;
    if (banner) {
        UIV3_DELETE_WITH_DTOR(banner, StageBanner_DtorWrapper);
        unit->banner = 0;
    }
    return unit;
}
