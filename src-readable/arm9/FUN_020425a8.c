// FUN_020425a8 - readable. matched: src/arm9/FUN_020425a8.c
/* Clamp blend_val to 255, record it on model, and apply it to slot 0 if occupied. */
#include <psz_model3d.h>

void Model3D_SetBlendByte(Model3D *model, s32 blend_val)
{
    AnimSlotCtrl *ctrl;

    if (blend_val >= ANIM_SLOT_BLEND_MAX)
        blend_val = ANIM_SLOT_BLEND_MAX;
    model->anim_blend_byte = blend_val;
    ctrl = model->anim_slots[0];
    if (ctrl) {
        ctrl->flags |= ANIM_SLOT_FLAG_BLEND;
        ctrl->blend_word = (ctrl->blend_word & ANIM_SLOT_PHASE_MASK) | ANIM_SLOT_PACK_BLEND(blend_val);
    }
}
