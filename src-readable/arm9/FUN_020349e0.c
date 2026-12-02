// FUN_020349e0 - readable. matched: src/arm9/FUN_020349e0.c
/* Look up the stage object's active slot descriptor, bind it, and apply its kind byte. */
#include <psz_stage_v2.h>

void StageObj_UpdateActiveSlot(StageObjV2 *stage_obj)
{
    StageSlotInfo *active_slot = StageObj_FindActiveSlot(stage_obj);
    if (active_slot) {
        StageObj_BindSlot(stage_obj, active_slot);
        StageObj_ApplySlotKind(stage_obj, active_slot->kind);
    }
}
