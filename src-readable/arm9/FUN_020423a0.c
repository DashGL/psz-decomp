// FUN_020423a0 - readable. matched: src/arm9/FUN_020423a0.c
/* Forward a two-argument blend animation call to the controller in slot_idx. */
#include <psz_model3d.h>

u32 Model3D_AttachBlendAnim(Model3D *model, s32 slot_idx, u32 anim_a, u32 anim_b)
{
    if (slot_idx > MODEL3D_ANIM_SLOT_NONE && slot_idx < MODEL3D_ANIM_SLOT_COUNT) {
        AnimSlotCtrl *ctrl = MODEL3D_ANIM_SLOT_AT(model, slot_idx);

        if (ctrl)
            return AnimSlotCtrl_AttachBlend(ctrl, anim_a, anim_b);
    }
    return 0;
}
