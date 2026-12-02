// FUN_020424fc - readable. matched: src/arm9/FUN_020424fc.c
/* Set the playback speed on the animation controller in slot_idx. */
#include <psz_model3d.h>

void Model3D_SetAnimSpeed(Model3D *model, s32 slot_idx, u32 speed)
{
    if (slot_idx > MODEL3D_ANIM_SLOT_NONE)
        if (slot_idx < MODEL3D_ANIM_SLOT_COUNT) {
            AnimSlotCtrl *ctrl = MODEL3D_ANIM_SLOT_AT(model, slot_idx);

            if (ctrl)
                AnimSlotCtrl_SetSpeed(ctrl, speed);
        }
}
