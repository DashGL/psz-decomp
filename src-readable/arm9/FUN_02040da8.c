// FUN_02040da8 - readable. matched: src/arm9/FUN_02040da8.c
/* Return 1 if the target frame falls within the active final-stage track's current step window. */
#include <psz_stage_ext.h>

s32 StageEvent_IsFrameInStep(StageEventCtrl *ctrl, s32 slot_idx, s32 target_frame)
{
    EventTrackSlot *track = ctrl->tracks + slot_idx;
    EventKindDesc *kind_desc;
    s32 cur_frame;
    s32 next_frame;
    if (track->stage_idx == -1)
        return 0;
    kind_desc = track->kind_desc;
    if (!kind_desc)
        return 0;
    if (track->stage_idx != kind_desc->stage_count - 1)
        return 0;
    if (track->paused == 1)
        return 0;
    cur_frame = StageExt_ModelGetAnimLength(ctrl->models[track->actor_slot].model3d, 0);
    next_frame = cur_frame + track->frame_step;
    if (target_frame >= cur_frame && target_frame < next_frame)
        return 1;
    return 0;
}
