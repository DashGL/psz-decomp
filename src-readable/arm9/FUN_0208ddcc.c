// FUN_0208ddcc - readable. matched: src/arm9/FUN_0208ddcc.c
/* Broadcast a player-emote packet (command 23) and apply the emote locally to the party member. */
#include <psz_net.h>
#pragma opt_dead_assignments off

void NetSync_SendPlayerEmote(void *unused_ctx, s32 slot_idx, s32 emote_id, s32 emote_val)
{
    NetEmotePkt pkt;
    NetActor *member;

    NetPacket_InitHeader(&pkt);
    NetPacket_SetMeta(&pkt, NET_PKT_GROUP_GAME, NET_CMD_PLAYER_EMOTE, sizeof(pkt));
    pkt.slot_idx = NET_SENTINEL_NONE;
    pkt.emote_id = NET_SENTINEL_NONE;
    pkt.emote_val = 0;
    pkt.slot_idx = slot_idx;
    pkt.emote_id = emote_id;
    pkt.emote_val = emote_val;
    NetSession_SendPacket(&pkt);
    member = PartyMgr_GetMemberActor(pkt.slot_idx);
    if (member)
        PlayerAction_ApplyEmote(member, pkt.emote_id, pkt.emote_val);
}
