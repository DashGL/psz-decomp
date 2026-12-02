// FUN_02040cd4 - readable. matched: src/arm9/FUN_02040cd4.c
/* Return the track ID for actor_key, or STAGE_V2_SENTINEL_NONE if no track matches. */
#include <psz_stage_v2.h>

u32 StageEventCtrl_GetTrackId(StageEventCtrlV2 *ctrl, u32 actor_key)
{
    StageEventTrackV2 *track = StageEventCtrl_FindTrack(ctrl, actor_key);
    if (track)
        return track->track_id;
    return STAGE_V2_SENTINEL_NONE;
}
