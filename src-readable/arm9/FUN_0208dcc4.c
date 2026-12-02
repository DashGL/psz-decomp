// FUN_0208dcc4 - readable. matched: src/arm9/FUN_0208dcc4.c
/* Initialize a 16-byte special-wait sync packet (command 16) with sentinel IDs and cleared flags. */
#include <psz_net.h>

void *NetSync_InitSpecialPacket(NetSpecialWaitPkt *pkt)
{
    NetPacket_InitHeader(pkt);
    NetPacket_SetMeta(pkt, NET_PKT_GROUP_GAME, NET_CMD_SPECIAL_WAIT, sizeof(*pkt));
    pkt->source_id = NET_SENTINEL_NONE;
    pkt->target_id = NET_SENTINEL_NONE;
    pkt->active_flag = 0;
    pkt->charge_pct = 0;
    pkt->reserved = 0;
    return pkt;
}
