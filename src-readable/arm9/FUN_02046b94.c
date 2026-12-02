// FUN_02046b94 - readable. matched: src/arm9/FUN_02046b94.c
/* Seek the model animation slot to target_frame if within [0, frame_limit). */
#include <psz_stage_v2.h>

u32 ModelAnimCtrl_SetFrame(ModelAnimCtrl *ctrl, s32 target_frame)
{
    if (ctrl->slot) {
        s32 frame_idx = target_frame;
        if (frame_idx >= 0 && frame_idx < ModelAnimSlot_GetLimit(ctrl->slot)) {
            ctrl->slot->frame = frame_idx;
            return 1;
        }
    }
    return 0;
}
