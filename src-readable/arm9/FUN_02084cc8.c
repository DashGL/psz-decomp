// FUN_02084cc8 - readable. matched: src/arm9/FUN_02084cc8.c
/* Scan party slots 0..3 and return the member UID of the first active actor, or 0 if none. */
#include <psz_gameplay_v3.h>

u32 PartyMgr_GetFirstActiveUid(void)
{
    s32 slot_idx;
    for (slot_idx = 0; slot_idx < PARTY_SLOT_COUNT; slot_idx++) {
        PartyActorView *actor = Gp3_PartyGetActorBySlot(slot_idx);
        if (actor)
            return actor->member_uid;
    }
    return 0;
}
