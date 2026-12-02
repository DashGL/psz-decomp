// FUN_020b3224 - readable. matched: src/arm9/FUN_020b3224.c
/* Destroy the owned stage debris unit array and base stage object, then free the group. */
#include <psz_ui_v3.h>

StageDebrisGroup *StageDebrisGroup_Delete(StageDebrisGroup *group)
{
    group->vtable = g_StageDebrisGroupVtable;
    if (group->units) {
        crt_delete_array(group->units, STAGE_DEBRIS_UNIT_BYTES, STAGE_DEBRIS_UNIT_COUNT, StageDebrisUnit_Dtor);
        group->units = 0;
    }
    StageObjBase_Dtor(group);
    psz_delete(group);
    return group;
}
