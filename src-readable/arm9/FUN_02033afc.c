// FUN_02033afc - readable. matched: src/arm9/FUN_02033afc.c
/* Allocate and register a Model3D instance and optionally attach an initial animation resource. */
#include <psz_stage_v4.h>

void *ResModelSlot_AllocModel3D(ResModelSlotHostV4 *host, s32 anim_idx, s32 mode, void *anim_res)
{
    void *model = psz_new(STAGE_MODEL3D_SIZE);
    if (model)
        model = Model3D_CtorExV4(model, host->res_handle, host->model_data, host->res_group, host->model_id, mode);
    if (model) {
        StageNodeList_AppendV4(host, model);
        if (anim_res && anim_idx > STAGE_V4_HANDLE_NONE && anim_idx < STAGE_ANIM_SLOT_MAX)
            Model3D_AttachAnimV4(model, anim_idx, anim_res);
        return model;
    }
    return 0;
}
