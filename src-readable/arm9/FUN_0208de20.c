// FUN_0208de20 - readable. matched: src/arm9/FUN_0208de20.c
/* Build and send an unreliable compact state packet (command 26) carrying three signed bytes. */
#include <psz_net.h>
#pragma opt_dead_assignments off

void NetSync_SendCompactState(void *unused_ctx, s8 slot_idx, s8 param_a, s8 param_b)
{
    NetCompactStatePkt pkt;

    NetPacket_InitHeader(&pkt);
    NetPacket_SetMeta(&pkt, NET_PKT_GROUP_GAME, NET_CMD_COMPACT_STATE, sizeof(pkt));
    pkt.slot_idx = NET_SENTINEL_NONE;
    pkt.reserved = 0;
    pkt.param_a = 0;
    pkt.param_b = 0;
    pkt.slot_idx = slot_idx;
    pkt.param_a = param_a;
    pkt.param_b = param_b;
    NetSession_SendPacketFast(&pkt);
}
