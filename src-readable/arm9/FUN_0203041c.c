// FUN_0203041c - readable. matched: src/arm9/FUN_0203041c.c
/* Release the stage object's move child collider if present, then refresh its active slot. */
#include <psz_stage_v2.h>

void StageObj_ReleaseMoveAndReset(StageObjV2 *stage_obj)
{
    if (stage_obj->move_child)
        StageMoveChild_Release(stage_obj->move_child);
    StageObj_UpdateActiveSlot(stage_obj);
}
