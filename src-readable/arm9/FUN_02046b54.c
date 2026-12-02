// FUN_02046b54 - readable. matched: src/arm9/FUN_02046b54.c
/* Return 1 when the model animation is finished or looping, 0 while before frame limit. */
#include <psz_stage_v2.h>

u32 ModelAnimCtrl_IsFinished(ModelAnimCtrl *ctrl)
{
    ModelAnimSlot *anim_slot = ctrl->slot;
    if (anim_slot && (ctrl->flags & MODEL_ANIM_FLAG_NONLOOP)) {
        s32 frame_limit = ModelAnimSlot_GetLimit(anim_slot);
        if (ctrl->slot->frame < frame_limit)
            return 0;
    }
    return 1;
}
