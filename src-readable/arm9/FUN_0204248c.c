// FUN_0204248c - readable. matched: src/arm9/FUN_0204248c.c
/* Set the current playback frame on the animation controller in slot_idx. */
#include <psz_model3d.h>

u32 Model3D_SetAnimFrame(Model3D *model, s32 slot_idx, u32 frame)
{
    if (slot_idx > MODEL3D_ANIM_SLOT_NONE && slot_idx < MODEL3D_ANIM_SLOT_COUNT) {
        AnimSlotCtrl *ctrl = MODEL3D_ANIM_SLOT_AT(model, slot_idx);

        if (ctrl)
            return AnimSlotCtrl_SetFrame(ctrl, frame);
    }
    return 0;
}
