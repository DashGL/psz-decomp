// FUN_02033170 - readable. matched: src/arm9/FUN_02033170.c
/* Advance the party tracker generation counter and refresh per-slot active flags for all 4 party slots. */
#include <psz_stage_col.h>

void StagePartyTrack_RefreshSlots(StagePartyTracker *tracker)
{
    int slot_idx;

    tracker->prev_generation = tracker->generation;
    tracker->generation++;
    for (slot_idx = 0; slot_idx < STAGE_PARTY_SLOT_COUNT; slot_idx++) {
        tracker->member_active[slot_idx] = 0;
        if (StageParty_GetMemberState(slot_idx) == STAGE_PARTY_MEMBER_ACTIVE)
            tracker->member_active[slot_idx] = 1;
    }
}
