// FUN_020b769c - readable. matched: src/arm9/FUN_020b769c.c
/* Return the member slot value at slot_idx (0..3), or -1 if out of bounds. */
#include <psz_engine_v2.h>

s32 PartyRec_GetMemberSlot(PartyRecSlotBlock *block, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < PARTY_REC_MEMBER_SLOTS)
        return block->member_slots[slot_idx];
    return PARTY_MEMBER_EMPTY;
}
