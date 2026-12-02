// FUN_02042388 - readable. matched: src/arm9/FUN_02042388.c
/* Detach and destroy all five animation slots on model. */
#include <psz_model3d.h>

void Model3D_DetachAllAnims(Model3D *model)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < MODEL3D_ANIM_SLOT_COUNT; slot_idx++)
        Model3D_DetachAnim(model, slot_idx);
}
