// FUN_02042580 - readable. matched: src/arm9/FUN_02042580.c
/* Return 1 when slot_idx holds an unpaused animation controller. */
#include <psz_model3d.h>

u32 Model3D_IsAnimActive(Model3D *model, s32 slot_idx)
{
    u32 active = 0;

    if (slot_idx > MODEL3D_ANIM_SLOT_NONE && slot_idx < MODEL3D_ANIM_SLOT_COUNT) {
        AnimSlotCtrl *ctrl = MODEL3D_ANIM_SLOT_AT(model, slot_idx);

        if (ctrl)
            if (!(ctrl->flags & ANIM_SLOT_FLAG_PAUSED))
                active = 1;
    }
    return active;
}
