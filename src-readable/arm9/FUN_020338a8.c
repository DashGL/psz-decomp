// FUN_020338a8 - readable. matched: src/arm9/FUN_020338a8.c
/* Drain child animations, release any loaded model handle, and reset all fields of a stage model slot. */
#include <psz_stage_col.h>

void StageModelSlot_Reset(StageModelSlot *model_slot)
{
    StageModel_DrainChildren(model_slot);
    if (model_slot->loaded)
        StageModel_ReleaseHandle(model_slot->model_handle);
    model_slot->model_handle = 0;
    model_slot->tex_handle = 0;
    model_slot->anim_handle = 0;
    model_slot->state = 0;
    model_slot->model_id = 0;
    model_slot->loaded = 0;
    model_slot->bound = 0;
    model_slot->resource_id = STAGE_MODEL_HANDLE_NONE;
}
