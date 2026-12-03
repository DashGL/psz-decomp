// FUN_02038238 - readable. matched: src/arm9/FUN_02038238.c
/* Load character appearance resources for a slot, bind model/texture and uniform scale, and optionally apply equipment. */
#include "psz_game_v9.h"

s32 CharVisual_LoadAndBind(G9CharVisualActor *actor, s32 mode)
{
    void *model_mgr = g_G9ModelMgr;
    void *res_mgr = g_G9CharResMgr;
    if (res_mgr) {
        G9CharRes_LoadAppearance(res_mgr, actor->char_data, actor->res_slot_idx);
        if (model_mgr) {
            actor->slot_pair = G9_AS_CHAR_SLOT_PAIR(G9CharRes_GetSlotPair(res_mgr, actor->res_slot_idx));
            if (actor->slot_pair) {
                actor->model_id = actor->slot_pair->model_id;
                actor->model_obj = G9ModelMgr_BindModel(model_mgr, actor->model_id, G9_MODEL_BIND_FLAGS, G9_MODEL_BIND_MASK);
                if (actor->model_obj) {
                    u32 scale_val;
                    actor->model_scale = G9CharData_ComputeScale(actor->char_data);
                    scale_val = actor->model_scale;
                    G9Model_SetScale(actor->model_obj, scale_val, scale_val, scale_val);
                }
                actor->tex_id = actor->slot_pair->tex_id;
                G9ModelMgr_BindTexture(model_mgr, actor->model_id, actor->tex_id);
                if (mode == G9_CHAR_MODE_EQUIP) {
                    G9CharRes_ApplyEquipment(res_mgr, actor->char_data, actor->res_slot_idx, actor->equip_param);
                    actor->visual_state = G9_CHAR_STATE_EQUIPPED;
                } else
                    actor->visual_state = G9_CHAR_STATE_READY;
            }
        }
        return 1;
    }
    return 0;
}
