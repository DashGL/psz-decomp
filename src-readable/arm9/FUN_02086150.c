// FUN_02086150 - readable. matched: src/arm9/FUN_02086150.c
/* Return the party member record for slot_idx when PartyMgr exists and member_id matches. */
#include <psz_gameplay_v2.h>

PartyMemberRecord *PartyMgr_GetMemberInfo(s32 slot_idx)
{
    PartyMgrGlobal *party_mgr = g_PartyMgr;
    if (party_mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT) {
        s32 byte_off = GP2_PARTY_MEMBER_OFFSET(slot_idx);
        if (GP2_PARTY_MEMBER_ID_AT(party_mgr, byte_off) == slot_idx)
            return GP2_PARTY_MEMBER_REC_AT(party_mgr, byte_off);
    }
    return 0;
}
