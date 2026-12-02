// FUN_02040c78 - readable. matched: src/arm9/FUN_02040c78.c
/* Update an actor's event track mode word and trigger a controller refresh. */
#include <psz_stage_v2.h>

void StageEventCtrl_SetTrackMode(StageEventCtrlV2 *ctrl, u32 actor_key, u32 mode_val)
{
    StageEventTrackV2 *track = StageEventCtrl_FindTrack(ctrl, actor_key);
    if (track) {
        track->mode = mode_val;
        StageEventCtrl_Refresh(ctrl);
    }
}
