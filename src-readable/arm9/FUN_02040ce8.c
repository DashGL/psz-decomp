// FUN_02040ce8 - readable. matched: src/arm9/FUN_02040ce8.c
/* Test whether the specified event flag bit is set on the actor's stage event track. */
#include <psz_stage_ext.h>

s32 StageEvent_TestTrackBit(const StageEventCtrl *ctrl, u32 actor_key, u32 bit_shift)
{
    EventTrackSlot *track = StageEvent_FindTrackByActor(ctrl, actor_key);
    if (track) {
        u32 bit_mask = 1u << bit_shift;
        return (track->event_bits & bit_mask) != 0;
    }
    return 0;
}
