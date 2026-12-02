// FUN_0208d560 - readable. matched: src/arm9/FUN_0208d560.c
/* Build and send a compact two-halfword game sync packet (command 2). */
#include <psz_net.h>
#pragma opt_dead_assignments off

void NetSync_SendTwoHalfwords(void *unused_ctx, u32 val_a, u32 val_b)
{
    NetTwoHalfwordPkt pkt;

    NetPacket_InitHeader(&pkt);
    NetPacket_SetMeta(&pkt, NET_PKT_GROUP_GAME, NET_CMD_TWO_HALFWORDS, sizeof(pkt));
    pkt.val_b = 0;
    pkt.val_a = NET_SENTINEL_NONE;
    pkt.val_b = val_b;
    pkt.val_a = val_a;
    NetSession_SendPacket(&pkt);
}
