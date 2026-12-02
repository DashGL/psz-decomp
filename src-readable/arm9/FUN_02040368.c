// FUN_02040368 - readable. matched: src/arm9/FUN_02040368.c
/* Reset all four stage event sub-tracks, clear header fields, and reset the auxiliary track. */
#include <psz_stage_v5.h>

void StageEventCtrl_ResetAllV5(EventCtrlV5 *ctrl)
{
    u32 track_idx;

    for (track_idx = 0; track_idx < EVENT_SLOT_COUNT; track_idx++)
        EventSubTrack_ClearV5(&ctrl->tracks[track_idx]);
    EventCtrl_ClearHeaderV5(ctrl);
    ctrl->state_flags = 0;
    ctrl->active_mask = 0;
    EventSubTrack_ClearV5(&ctrl->extra_track);
    ctrl->tail_state = 0;
}
