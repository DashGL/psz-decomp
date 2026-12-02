// FUN_020425f4 - readable. matched: src/arm9/FUN_020425f4.c
/* Bind ctrl into slot_idx when slot_idx is valid and the slot is currently empty. */
#include <psz_model3d.h>

void Model3D_BindAnimSlot(Model3D *model, AnimSlotCtrl *ctrl, s32 slot_idx)
{
    if (slot_idx != MODEL3D_ANIM_SLOT_NONE) {
        AnimSlotCtrl **slot_ptr = MODEL3D_ANIM_SLOT_PTR(model, slot_idx);

        if (!*slot_ptr)
            *slot_ptr = ctrl;
    }
}
