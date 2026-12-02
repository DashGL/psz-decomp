// FUN_020b74a8 - readable. matched: src/arm9/FUN_020b74a8.c
/* Reset all fields of a party record entry and clear its four member slots to -1. */
#include <psz_engine_v2.h>

void PartyRec_ResetEntry(PartyRecEntry *entry)
{
    s32 slot_idx = 0;

    entry->flags = 0;
    entry->state_a = 0;
    entry->state_b = 0;
    entry->reserved = 0;
    do {
        entry->counts[slot_idx] = 0;
        entry->members[slot_idx] = PARTY_MEMBER_EMPTY;
        slot_idx++;
    } while (slot_idx < PARTY_REC_MEMBER_SLOTS);
}
