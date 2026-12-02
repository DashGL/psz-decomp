// FUN_02042460 - readable. matched: src/arm9/FUN_02042460.c
/* Return 1 if the animation controller in slot_idx has its loop flag set. */
#include <psz_model3d.h>

s32 Model3D_IsAnimLooping(Model3D *model, s32 slot_idx)
{
    if (slot_idx > MODEL3D_ANIM_SLOT_NONE && slot_idx < MODEL3D_ANIM_SLOT_COUNT) {
        AnimSlotCtrl *ctrl = model->anim_slots[slot_idx];

        if (ctrl) {
            if (ctrl->flags & ANIM_SLOT_FLAG_LOOP)
                return 1;
            return 0;
        }
    }
    return 0;
}
