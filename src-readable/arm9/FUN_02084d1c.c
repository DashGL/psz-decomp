// FUN_02084d1c - readable. matched: src/arm9/FUN_02084d1c.c
/* Classify the relationship between two party indices: 0 invalid, 1 same, 2 online-other, 3 offline-other. */
#include <psz_gameplay_v3.h>

int PartyMgr_ClassifySlotMatch(s32 slot_a, s32 slot_b)
{
    if (slot_a == PARTY_INDEX_NONE)
        return 0;
    if (slot_a == slot_b)
        return 1;
    if (Gp3_PartyStateIsOnline(g_PartyGlobalState))
        return 2;
    return 3;
}
