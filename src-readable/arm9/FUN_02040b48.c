// FUN_02040b48 - readable. matched: src/arm9/FUN_02040b48.c
/* Tear down every 280-byte event track in the controller and free the track array. */
#include <psz_stage_v2.h>

void StageEventCtrl_ReleaseTracks(StageEventCtrlV2 *ctrl)
{
    if (ctrl->tracks) {
        s32 track_idx;
        for (track_idx = 0; track_idx < ctrl->track_count; track_idx++)
            StageEventTrack_Teardown(ctrl, &ctrl->tracks[track_idx]);
        psz_free_raw(ctrl->tracks);
        ctrl->tracks = 0;
    }
}
