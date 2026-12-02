// FUN_020423c8 - readable. matched: src/arm9/FUN_020423c8.c
/* Forward a primary animation attachment call to the controller in slot_idx. */
#include <psz_model3d.h>

u32 Model3D_AttachAnimA(Model3D *model, s32 slot_idx, u32 anim_arg)
{
    if (slot_idx > MODEL3D_ANIM_SLOT_NONE && slot_idx < MODEL3D_ANIM_SLOT_COUNT) {
        AnimSlotCtrl *ctrl = MODEL3D_ANIM_SLOT_AT(model, slot_idx);

        if (ctrl)
            return AnimSlotCtrl_AttachA(ctrl, anim_arg);
    }
    return 0;
}
