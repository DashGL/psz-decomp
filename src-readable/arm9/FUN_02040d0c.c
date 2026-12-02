// FUN_02040d0c - readable. matched: src/arm9/FUN_02040d0c.c
/* Clear the specified event flag bit on the actor's stage event track if present. */
#include <psz_stage_ext.h>

void StageEvent_ClearTrackBit(const StageEventCtrl *ctrl, u32 actor_key, u32 bit_shift)
{
    EventTrackSlot *track = StageEvent_FindTrackByActor(ctrl, actor_key);
    if (track) {
        u32 bit_mask = 1u << bit_shift;
        track->event_bits &= ~bit_mask;
    }
}
