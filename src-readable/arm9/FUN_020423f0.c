// FUN_020423f0 - readable. matched: src/arm9/FUN_020423f0.c
/* Forward a secondary animation attachment call to the controller in slot_idx. */
#include <psz_model3d.h>

u32 Model3D_AttachAnimB(Model3D *model, s32 slot_idx, u32 anim_arg)
{
    if (slot_idx > MODEL3D_ANIM_SLOT_NONE && slot_idx < MODEL3D_ANIM_SLOT_COUNT) {
        AnimSlotCtrl *ctrl = MODEL3D_ANIM_SLOT_AT(model, slot_idx);

        if (ctrl)
            return AnimSlotCtrl_AttachB(ctrl, anim_arg);
    }
    return 0;
}
