// FUN_02040ca8 - readable. matched: src/arm9/FUN_02040ca8.c
/* Find the stage event track slot matching the specified actor slot key, or return NULL. */
#include <psz_stage_ext.h>

EventTrackSlot *StageEvent_FindTrackByActor(const StageEventCtrl *ctrl, u32 actor_key)
{
    EventTrackSlot *track = ctrl->tracks;
    s32 total = ctrl->track_count;
    s32 slot_idx;
    for (slot_idx = 0; slot_idx < total; slot_idx++, track++)
        if (STAGE_EXT_TO_U32(track->actor_slot) == actor_key)
            return track;
    return 0;
}
