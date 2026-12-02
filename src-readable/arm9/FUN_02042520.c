// FUN_02042520 - readable. matched: src/arm9/FUN_02042520.c
/* Return the bound animation resource pointer for slot_idx, or NULL if empty. */
#include <psz_model3d.h>

void *Model3D_GetAnimResource(Model3D *model, s32 slot_idx)
{
    if (slot_idx > MODEL3D_ANIM_SLOT_NONE && slot_idx < MODEL3D_ANIM_SLOT_COUNT) {
        AnimSlotCtrl *ctrl = model->anim_slots[slot_idx];

        if (ctrl)
            return ctrl->resource;
    }
    return 0;
}
