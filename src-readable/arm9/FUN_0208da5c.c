// FUN_0208da5c - readable. matched: src/arm9/FUN_0208da5c.c
/* Build and send a 12-byte sync packet (command 10) carrying an actor ID and byte payload. */
#include <psz_net.h>
#pragma opt_dead_assignments off

void NetSync_SendByteParam(void *unused_ctx, u32 actor_id, u32 param_val)
{
    NetByteParamPkt pkt;

    NetPacket_InitHeader(&pkt);
    pkt.actor_id = NET_SENTINEL_NONE;
    pkt.payload[0] = 0;
    pkt.payload[1] = 0;
    pkt.payload[2] = 0;
    pkt.payload[3] = 0;
    NetPacket_SetMeta(&pkt, NET_PKT_GROUP_GAME, NET_CMD_BYTE_PARAM, sizeof(pkt));
    pkt.actor_id = actor_id;
    pkt.payload[0] = param_val;
    NetSession_SendPacket(&pkt);
}
