// FUN_02042418 - readable. matched: src/arm9/FUN_02042418.c
/* Return whether the animation in slot_idx has finished (1 when empty or out of range). */
#include <psz_model3d.h>

u32 Model3D_IsAnimFinished(Model3D *model, s32 slot_idx)
{
    if (slot_idx > MODEL3D_ANIM_SLOT_NONE)
        if (slot_idx < MODEL3D_ANIM_SLOT_COUNT) {
            AnimSlotCtrl *ctrl = MODEL3D_ANIM_SLOT_AT(model, slot_idx);

            if (ctrl)
                return AnimSlotCtrl_IsFinished(ctrl);
        }
    return 1;
}
