// FUN_02042560 - readable. matched: src/arm9/FUN_02042560.c
/* Resume the animation controller in slot_idx if occupied. */
#include <psz_model3d.h>

void Model3D_ResumeAnim(Model3D *model, s32 slot_idx)
{
    if (slot_idx > MODEL3D_ANIM_SLOT_NONE)
        if (slot_idx < MODEL3D_ANIM_SLOT_COUNT) {
            AnimSlotCtrl *ctrl = MODEL3D_ANIM_SLOT_AT(model, slot_idx);

            if (ctrl)
                AnimSlotCtrl_Resume(ctrl);
        }
}
