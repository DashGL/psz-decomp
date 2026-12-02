// FUN_020331a0 - readable. matched: src/arm9/FUN_020331a0.c
/* Return 1 if the party tracker is forced active or any tracked party slot is currently active. */
#include <psz_stage_col.h>

int StagePartyTrack_HasActiveMember(StagePartyTracker *tracker)
{
    int slot_idx;

    if (tracker->force_active)
        return 1;
    for (slot_idx = 0; slot_idx < STAGE_PARTY_SLOT_COUNT; slot_idx++)
        if (tracker->member_active[slot_idx] && StageParty_GetMemberState(slot_idx) == STAGE_PARTY_MEMBER_ACTIVE)
            return 1;
    return 0;
}
