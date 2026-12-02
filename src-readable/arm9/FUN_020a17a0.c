// FUN_020a17a0 - readable. matched: src/arm9/FUN_020a17a0.c
/* Destroy the owned stage prop unit array and base stage object, then free the group. */
#include <psz_ui_v3.h>

StagePropGroup *StagePropGroup_Delete(StagePropGroup *group)
{
    group->vtable = g_StagePropGroupVtable;
    if (group->units) {
        crt_delete_array(group->units, STAGE_PROP_UNIT_BYTES, STAGE_PROP_UNIT_COUNT, StagePropUnit_Dtor);
        group->units = 0;
    }
    StageObjBase_Dtor(group);
    psz_delete(group);
    return group;
}
