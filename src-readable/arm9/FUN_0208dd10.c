// FUN_0208dd10 - readable. matched: src/arm9/FUN_0208dd10.c
/* Build and send a 20-byte door-event sync packet (command 17) with two 4-byte keys and two words. */
#include <psz_net.h>
#pragma opt_dead_assignments off

void NetSync_SendDoorEvent(void *unused_ctx, NetKey4 *key_a, u8 *key_b, s32 arg_x, s32 arg_y)
{
    NetDoorEventPkt pkt;

    NetPacket_InitHeader(&pkt);
    NetPacket_SetMeta(&pkt, NET_PKT_GROUP_GAME, NET_CMD_DOOR_EVENT, sizeof(pkt));
    pkt.key_a.bytes[0] = NET_SENTINEL_NONE;
    pkt.key_a.bytes[1] = NET_SENTINEL_NONE;
    pkt.key_a.bytes[2] = NET_SENTINEL_NONE;
    pkt.key_a.bytes[3] = NET_SENTINEL_NONE;
    pkt.key_b[0] = 0;
    pkt.key_b[1] = 0;
    pkt.key_b[2] = 0;
    pkt.key_b[3] = 0;
    pkt.arg_x = 0;
    pkt.arg_y = 0;
    pkt.key_a = *key_a;
    pkt.key_b[0] = key_b[0];
    pkt.key_b[1] = key_b[1];
    pkt.key_b[2] = key_b[2];
    pkt.key_b[3] = key_b[3];
    pkt.arg_x = arg_x;
    pkt.arg_y = arg_y;
    NetSession_SendPacket(&pkt);
}
