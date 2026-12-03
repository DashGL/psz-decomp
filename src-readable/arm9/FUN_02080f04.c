// FUN_02080f04 - readable. matched: src/arm9/FUN_02080f04.c
/* Construct a 20-slot field gimmick controller, bind both vtables, zero its tracks, and allocate its helper object. */
#include "psz_game_v8.h"

G8FieldGimmickCtrl *FieldGimmickCtrl_Ctor(G8FieldGimmickCtrl *ctrl, void *param_ptr)
{
    VecFx32 init_pos;
    int slot_idx;
    void *helper;
    G8StageObj_BaseCtor(ctrl, param_ptr, G8_GIMMICK_BASE_TYPE);
    G8StageObj_InitSubBase(&ctrl->vtable_secondary, G8StageObj_GetGroupId(ctrl), 1);
    ctrl->vtable_primary = &g_G8GimmickVtablePrimary;
    ctrl->vtable_secondary = &g_G8GimmickVtableSecondary;
    ctrl->meta_id = ctrl->meta->meta_id;
    ctrl->owner_handle = G8StageObj_GetOwnerHandle(ctrl);
    ctrl->helper_obj = 0;
    ctrl->state_50 = 0;
    ctrl->active_slot = 0;
    ctrl->flag_55 = 0;
    ctrl->state_58 = 0;
    ctrl->state_5c = 0;
    ctrl->state_60 = 0;
    ctrl->counter_b4 = 0;
    ctrl->state_b8 = 0;
    init_pos = ctrl->pos;
    ctrl->base_y = init_pos.y;
    for (slot_idx = 0; slot_idx < G8_GIMMICK_TRACK_SLOTS; slot_idx++) {
        ctrl->track_a[slot_idx] = 0;
        ctrl->track_b[slot_idx] = 0;
    }
    ctrl->active_slot = G8Rand_NextU8(G8_GIMMICK_TRACK_SLOTS);
    ctrl->phase = 0;
    ctrl->max_phase = 4;
    helper = psz_new(G8_GIMMICK_HELPER_SIZE);
    if (helper)
        helper = G8StageHelper_Init(helper, ctrl->meta_id, 1, 1);
    ctrl->helper_obj = helper;
    return ctrl;
}
