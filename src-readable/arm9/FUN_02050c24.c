// FUN_02050c24 - readable. matched: src/arm9/FUN_02050c24.c
/* Construct a stage model slot with its vtable, cleared handles/counters, and invalid model ID. */
#include <psz_gameplay_v3.h>

StageModelSlot *StageModelSlot_Ctor(StageModelSlot *slot)
{
    slot->vtable = g_StageModelSlotVtbl;
    slot->anim_handle = 0;
    slot->anim_state = 0;
    slot->ref_count = 0;
    slot->loaded_flag = 0;
    slot->model_id = STAGE_MODEL_ID_NONE;
    return slot;
}
