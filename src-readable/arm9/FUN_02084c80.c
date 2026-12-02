// FUN_02084c80 - readable. matched: src/arm9/FUN_02084c80.c
/* Find the party slot index (0..3) whose actor owner matches the local player descriptor. */
#include <psz_gameplay_v4.h>

s32 PartyMgr_FindLocalMemberIndex(void)
{
    u8 local_desc[4];
    s32 slot_idx;

    Gp4_CopyLocalDesc(local_desc, g_AreaGlobalInfo->local_desc);
    for (slot_idx = 0; slot_idx < PARTY_SLOT_COUNT; slot_idx++) {
        PartyActorRecord *actor_rec = Gp4_PartyGetActorRecord(slot_idx);
        if (actor_rec && Gp4_PartyMatchOwnerDesc(local_desc, actor_rec->owner_id) == 1)
            return slot_idx;
    }
    return 0;
}
