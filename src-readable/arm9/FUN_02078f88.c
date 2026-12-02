// FUN_02078f88 - readable. matched: src/arm9/FUN_02078f88.c
/* Select model resource variant 0 or 1 on a field NPC, binding secondary combination for variant 1. */
#include <psz_gameplay_v5.h>

void FieldNpcObj_SelectModelVariant(FieldNpcObj *npc, s32 variant_idx)
{
    void *cam_mgr;
    void *model_obj;

    if (variant_idx < 0 || variant_idx >= NPC_RES_SLOT_COUNT)
        return;
    cam_mgr = g_FieldCamMgrUnk;
    if (!cam_mgr)
        return;
    model_obj = npc->model_handle;
    if (!model_obj)
        return;
    FieldNpc_BindPrimaryRes(cam_mgr, model_obj, npc->res_ids[variant_idx]);
    if (variant_idx == 1) {
        FieldNpc_BindSecondaryRes(cam_mgr, model_obj, npc->res_ids[1], NPC_RES_ID_NONE);
        FieldNpc_ApplyCombinedRes(cam_mgr, model_obj, npc->res_ids[0]);
    }
    npc->active_variant_timer = 0;
    npc->active_variant_idx = variant_idx;
}
