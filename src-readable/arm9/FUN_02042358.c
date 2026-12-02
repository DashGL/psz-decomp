// FUN_02042358 - readable. matched: src/arm9/FUN_02042358.c
/* Destroy and clear the animation controller in slot_idx, returning 1 if occupied. */
#include <psz_model3d.h>

s32 Model3D_DetachAnim(Model3D *model, s32 slot_idx)
{
    if (slot_idx > MODEL3D_ANIM_SLOT_NONE && slot_idx < MODEL3D_ANIM_SLOT_COUNT) {
        AnimSlotCtrl **slot_ptr = &model->anim_slots[slot_idx];
        AnimSlotCtrl *ctrl = *slot_ptr;

        if (ctrl) {
            if (ctrl) {
                MODEL3D_DELETE_ANIM_CTRL(ctrl);
                *slot_ptr = 0;
            }
            return 1;
        }
    }
    return 0;
}
