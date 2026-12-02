// FUN_02072400 - readable. matched: src/arm9/FUN_02072400.c
/* Reset a collider slot entry to its unbound default configuration. */
#include <psz_action_ui.h>

ColliderSlot *ColliderSlot_Reset(ColliderSlot *slot)
{
    u32 param_idx;

    slot->sub_flag = 0;
    slot->collider_handle = COLLIDER_HANDLE_NONE;
    slot->pos_x = 0;
    slot->pos_z = 0;
    slot->yaw = 0;
    slot->flags = 0;
    slot->state_byte = 0;
    slot->kind_id = 0;
    slot->owner_id = 0;
    slot->layer_mask = COLLIDER_DEFAULT_LAYER_MASK;
    slot->radius_scale = FX32_ONE;
    for (param_idx = 0; param_idx < COLLIDER_PARAM_COUNT; param_idx++)
        slot->params[param_idx] = 0;
    return slot;
}
