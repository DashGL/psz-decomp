// FUN_0208d5d0 - readable. matched: src/arm9/FUN_0208d5d0.c
/* Initialize a 24-byte positional action sync packet (command 3) with default fields. */
#include <psz_net.h>

void *NetSync_InitActionPosPacket(NetActionPosPkt *pkt)
{
    NetPacket_InitHeader(pkt);
    NetPacket_SetMeta(pkt, NET_PKT_GROUP_GAME, NET_CMD_ACTION_POS, sizeof(*pkt));
    pkt->pos_x = 0;
    pkt->pos_z = 0;
    pkt->arg_a = 0;
    pkt->arg_b = 0;
    pkt->action_kind = 0;
    pkt->mode_id = 0;
    pkt->actor_id = NET_SENTINEL_NONE;
    return pkt;
}
