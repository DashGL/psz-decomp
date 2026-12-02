// FUN_02033904 - readable. matched: src/arm9/FUN_02033904.c
/* Construct a stage model slot with its vtable pointer, zeroed handles, and invalid IDs. */
#include <psz_stage_col.h>

StageModelSlot *StageModelSlot_Ctor(StageModelSlot *model_slot)
{
    model_slot->vtable = g_StageModelSlotVtable;
    model_slot->state = 0;
    model_slot->model_handle = 0;
    model_slot->tex_handle = 0;
    model_slot->anim_handle = 0;
    model_slot->model_id = 0;
    model_slot->sub_state = 0;
    model_slot->priority = 0xff;
    model_slot->loaded = 0;
    model_slot->bound = 0;
    model_slot->slot_id = STAGE_MODEL_SLOT_INVALID;
    model_slot->resource_id = STAGE_MODEL_HANDLE_NONE;
    return model_slot;
}
