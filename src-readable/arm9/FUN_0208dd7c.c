// FUN_0208dd7c - readable. matched: src/arm9/FUN_0208dd7c.c
/* Build and send a 12-byte trigger-event sync packet (command 28) with a 4-byte key and two shorts. */
#include <psz_net.h>
#pragma opt_dead_assignments off

void NetSync_SendTriggerEvent(void *unused_ctx, NetKey4 *desc, s16 arg_a, s16 arg_b)
{
    NetTriggerEventPkt pkt;

    NetPacket_InitHeader(&pkt);
    NetPacket_SetMeta(&pkt, NET_PKT_GROUP_GAME, NET_CMD_TRIGGER_EVENT, sizeof(pkt));
    pkt.desc.bytes[0] = NET_SENTINEL_NONE;
    pkt.desc.bytes[1] = NET_SENTINEL_NONE;
    pkt.desc.bytes[2] = NET_SENTINEL_NONE;
    pkt.desc.bytes[3] = NET_SENTINEL_NONE;
    pkt.arg_a = 0;
    pkt.arg_b = 0;
    pkt.desc = *desc;
    pkt.arg_a = arg_a;
    pkt.arg_b = arg_b;
    NetSession_SendPacket(&pkt);
}
