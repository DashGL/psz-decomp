// FUN_02042278 - readable. matched: src/arm9/FUN_02042278.c
/* Allocate, initialize, and bind a new animation slot controller for resource at slot_idx. */
#include <psz_model3d.h>

AnimSlotCtrl *Model3D_CreateAnimSlot(Model3D *model, void *resource, s32 slot_idx)
{
    AnimSlotCtrl *ctrl = psz_new(MODEL3D_ANIM_CTRL_BYTES);

    if (ctrl)
        ctrl = AnimSlotCtrl_Init(ctrl, model->res_mdl, model->render_ctx, model->render_obj, resource, model->anim_init_param, slot_idx);
    if (ctrl) {
        u32 has_blend = PSZ_M3D_BOOL_INT(model->anim_blend_byte);
        if (has_blend)
            AnimSlotCtrl_SetBlendParam(ctrl, MODEL3D_BLEND_BYTE_VOL(model));
        Model3D_BindAnimSlot(model, ctrl, slot_idx);
        return ctrl;
    }
    return 0;
}
