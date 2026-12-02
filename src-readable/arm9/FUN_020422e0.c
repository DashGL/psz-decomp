// FUN_020422e0 - readable. matched: src/arm9/FUN_020422e0.c
/* Enable blending on ctrl and store blend_val in the top byte of blend_word. */
#include <psz_model3d.h>

AnimSlotCtrl *AnimSlotCtrl_SetBlendParam(AnimSlotCtrl *ctrl, u32 blend_val)
{
    ctrl->flags |= ANIM_SLOT_FLAG_BLEND;
    ctrl->blend_word = (ctrl->blend_word & ANIM_SLOT_PHASE_MASK) | (blend_val << ANIM_SLOT_BLEND_SHIFT);
    return ctrl;
}
