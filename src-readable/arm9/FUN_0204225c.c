// FUN_0204225c - readable. matched: src/arm9/FUN_0204225c.c
/* Return the animation slot controller for slot_idx in [0, 5), or NULL if out of range. */
#include <psz_model3d.h>

AnimSlotCtrl *Model3D_GetAnimSlot(Model3D *model, s32 slot_idx)
{
    if (slot_idx > MODEL3D_ANIM_SLOT_NONE && slot_idx < MODEL3D_ANIM_SLOT_COUNT)
        return MODEL3D_ANIM_SLOT_AT(model, slot_idx);
    return 0;
}
