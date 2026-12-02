// FUN_020424b4 - readable. matched: src/arm9/FUN_020424b4.c
/* Return the frame length of the animation in slot_idx, or 0 if empty. */
#include <psz_model3d.h>

u32 Model3D_GetAnimLength(Model3D *model, s32 slot_idx)
{
    if (slot_idx > MODEL3D_ANIM_SLOT_NONE)
        if (slot_idx < MODEL3D_ANIM_SLOT_COUNT) {
            AnimSlotCtrl *ctrl = MODEL3D_ANIM_SLOT_AT(model, slot_idx);

            if (ctrl)
                return AnimSlotCtrl_GetLength(ctrl);
        }
    return 0;
}
