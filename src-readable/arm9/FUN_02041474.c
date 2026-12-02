// FUN_02041474 - readable. matched: src/arm9/FUN_02041474.c
/* Return 1 when the indexed stage event track's next animation frame reaches its duration. */
#include <psz_stage_ext.h>

s32 StageEvent_IsTrackComplete(StageEventCtrl *ctrl, s32 slot_idx)
{
    EventTrackSlot *track = ctrl->tracks + slot_idx;
    s32 cur_frame;
    if (track->stage_idx == -1)
        return 0;
    if (!track->kind_desc)
        return 0;
    cur_frame = StageExt_ModelGetAnimLength(ctrl->models[track->actor_slot].model3d, 0);
    cur_frame += track->frame_step;
    return cur_frame >= track->duration;
}
