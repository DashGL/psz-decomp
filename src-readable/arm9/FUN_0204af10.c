// FUN_0204af10 - readable. matched: src/arm9/FUN_0204af10.c
/* Construct a base AuraFxBase sub-object with default transforms, matrix, and cleared resource slots. */
#include <psz_stage_v5.h>

AuraFxBaseV5 *AuraFxBase_CtorAltV5(AuraFxBaseV5 *fx)
{
    VecFx32 zero_scale;
    VecFx32 zero_pos;
    s32 slot_idx;

    STAGE_V5_ASSIGN_VTABLE(fx->vtable, g_AuraFxBaseVtableV5);
    fx->_unk04 = 0;
    fx->res_count = FX_V5_DEFAULT_RES_SLOTS;
    fx->_unk0c = 0;
    fx->_unk10 = 0;
    fx->res_ptrs = g_AuraFxDefaultResWordsV5;
    fx->model = 0;
    AuraFx_InitSubNameV5(&fx->_unk34, g_AuraFxDefaultResNameV5);
    fx->init_timer = 0;
    fx->lifetime = 0;
    fx->step_speed = FX32_ONE;
    zero_scale.z = zero_scale.y = zero_scale.x = 0;
    fx->scale = zero_scale;
    zero_pos.z = zero_pos.y = zero_pos.x = 0;
    fx->pos = zero_pos;
    fx->rot_x = 0;
    fx->rot_y = 0;
    fx->rot_z = 0;
    fx->elapsed = 0;
    fx->_unk98 = STAGE_V5_HANDLE_NONE;
    fx->sfx_bank = 0;
    fx->sfx_id = STAGE_V5_HANDLE_NONE;
    fx->sfx_prio = STAGE_V5_HANDLE_NONE;
    fx->alpha = STAGE_V5_HANDLE_NONE;
    fx->state = 0;
    fx->_unkb0 = FX_V5_DEFAULT_ALPHA_MODE;
    fx->_unkb4 = FX_V5_DEFAULT_ALPHA_MODE;
    fx->_unkb8 = 0;
    fx->_unkbc = 0;
    fx->prev_alpha = fx->alpha;
    fx->prev_scale = fx->scale;
    fx->_unke0 = 0;
    fx->flags = 0;
    fx->owner_id = STAGE_V5_HANDLE_NONE;
    fx->_unkec = 0;
    fx->_unkf0 = 0;
    fx->_unkf4 = 0;
    fx->_unkf8 = 0;
    fx->layer_id = FX_V5_DEFAULT_LAYER_ID;
    for (slot_idx = 0; slot_idx < FX_V5_DEFAULT_RES_SLOTS; slot_idx++)
        fx->res_ptrs.w[slot_idx] = 0;
    Mtx33_IdentityRawV5(&fx->rot_mtx);
    ItemKey_ClearV5(fx->item_key);
    return fx;
}
