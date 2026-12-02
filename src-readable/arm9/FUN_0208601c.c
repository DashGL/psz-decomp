// FUN_0208601c - readable. matched: src/arm9/FUN_0208601c.c
/* Handle a party member area-sync packet and hide or reveal the peer actor when entering/leaving our room. */
#include <psz_game_v6.h>

void PartyState_HandleAreaSync(G6PartyAreaSyncPkt *pkt)
{
    s32 member_id;
    s32 slot_off;
    u8 local_key[4];

    if (!g_PartyStateMgr)
        return;
    member_id = pkt->member_id;
    if (member_id < 0 || member_id >= G6_PARTY_MEMBER_COUNT)
        return;
    slot_off = 148 * member_id;
    if (G6_AS_PARTY_PEER_SLOT(g_PartyStateMgr, slot_off)->member_id != member_id)
        return;
    PartyAreaKey_Copy(G6_PARTY_PEER_KEY(g_PartyStateMgr, slot_off), pkt->area_key);
    if (g_PartyStateMgr->local_member_id == G6_AS_PARTY_PEER_SLOT(g_PartyStateMgr, slot_off)->member_id)
        return;
    if (!(g_PartyStateMgr->sync_flags & 1))
        return;
    StageKey_Read(local_key, &g_FieldDataMgr->stage_key_b);
    {
        G6PlayerActor *peer_actor = G6_AS_PARTY_PEER_SLOT(g_PartyStateMgr, slot_off)->actor;
        if (!peer_actor || G6_ENUM_ZERO(peer_actor->actor_flags & 8u))
            return;
        if (PartyAreaKey_Equals(G6_PARTY_PEER_KEY(g_PartyStateMgr, slot_off), local_key)) {
            peer_actor = G6_AS_PARTY_PEER_SLOT(g_PartyStateMgr, slot_off)->actor;
            if (G6_ENUM_BOOL(peer_actor->actor_flags & 0x01000000u)) {
                peer_actor->actor_flags &= ~1u;
                G6_AS_PARTY_PEER_SLOT(g_PartyStateMgr, slot_off)->actor->actor_flags &= ~2u;
            }
        } else {
            G6_AS_PARTY_PEER_SLOT(g_PartyStateMgr, slot_off)->actor->actor_flags |= 1u;
            G6_AS_PARTY_PEER_SLOT(g_PartyStateMgr, slot_off)->actor->actor_flags |= 2u;
            G6_AS_PARTY_PEER_SLOT(g_PartyStateMgr, slot_off)->actor->actor_flags &= 0xfeffffffu;
            PartyActor_NotifyLeave(G6_AS_U32(member_id), 1);
        }
    }
}
