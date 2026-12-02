// FUN_02040c94 - readable. matched: src/arm9/FUN_02040c94.c
/* Store a parameter word on the event track matching actor_key and return the track. */
#include <psz_stage_v2.h>

StageEventTrackV2 *StageEventCtrl_SetTrackParam(StageEventCtrlV2 *ctrl, u32 actor_key, u32 user_val)
{
    StageEventTrackV2 *track = StageEventCtrl_FindTrack(ctrl, actor_key);
    if (track)
        track->user_arg = user_val;
    return track;
}
