// FUN_0208d98c - readable. matched: src/arm9/FUN_0208d98c.c
/* Initialize a 24-byte entity movement sync packet (command 12) with zero pose and sentinel ID. */
#include <psz_net.h>

NetEntityMovePkt *NetSync_InitEntityMovePkt(NetEntityMovePkt *pkt)
{
    NetPacket_InitHeader(pkt);
    NetPacket_SetMeta(pkt, NET_PKT_GROUP_GAME, NET_CMD_ENTITY_MOVE, sizeof(*pkt));
    pkt->pos_x = 0;
    pkt->pos_y = 0;
    pkt->pos_z = 0;
    pkt->yaw = 0;
    pkt->mode = 0;
    pkt->kind = 0;
    pkt->entity_id = NET_ENTITY_ID_NONE;
    return pkt;
}
