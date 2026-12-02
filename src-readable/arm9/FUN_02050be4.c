// FUN_02050be4 - readable. matched: src/arm9/FUN_02050be4.c
/* Release any loaded model handle in the stage model slot and reset all slot fields. */
#include <psz_gameplay_v2.h>

void StageModelSlot_Reset(StageModelSlot *slot)
{
    if (slot->loaded_flag)
        Gp2_StageModelRelease(slot->anim_handle);
    slot->anim_handle = 0;
    slot->anim_state = 0;
    slot->model_id = STAGE_MODEL_ID_NONE;
    slot->loaded_flag = 0;
}
