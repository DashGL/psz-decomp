// FUN_020425d8 - readable. matched: src/arm9/FUN_020425d8.c
/* Clear model blend_byte and disable blending on slot 0 if occupied. */
#include <psz_model3d.h>

void Model3D_ClearBlendByte(Model3D *model)
{
    AnimSlotCtrl *ctrl;

    model->anim_blend_byte = 0;
    ctrl = model->anim_slots[0];
    if (ctrl)
        ctrl->flags &= ~ANIM_SLOT_FLAG_BLEND;
}
