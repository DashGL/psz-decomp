// FUN_02040d44 - readable. matched: src/arm9/FUN_02040d44.c
/* Return 1 when an unpaused track on its final stage will reach its duration within two steps. */
#include <psz_stage_ext.h>

s32 StageEvent_IsTrackEnding(StageEventCtrl *ctrl, s32 slot_idx)
{
    EventTrackSlot *track = ctrl->tracks + slot_idx;
    EventKindDesc *kind_desc;
    s32 cur_frame;
    s32 frame_step;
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
    frame_step = track->frame_step;
    cur_frame += frame_step;
    if (cur_frame + frame_step >= track->duration)
        return 1;
    return 0;
}
