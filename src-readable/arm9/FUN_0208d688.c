// FUN_0208d688 - readable. matched: src/arm9/FUN_0208d688.c
/* Build and send a player parameter sync packet (command 5) carrying two IDs and compact metadata. */
#include <psz_net.h>

void NetSync_SendPlayerParam(void *unused_ctx, s32 primary_id, s32 param_val, s32 param_flag, s8 slot_idx, s32 secondary_id)
{
    NetPlayerParamPkt pkt;

    NetPacket_InitHeader(&pkt);
    NetPacket_SetMeta(&pkt, NET_PKT_GROUP_GAME, NET_CMD_PLAYER_PARAM, sizeof(pkt));
    pkt.param_val = 0;
    pkt.param_flag = 0;
    pkt.slot_idx = NET_SENTINEL_NONE;
    pkt.primary_id = NET_SENTINEL_NONE;
    pkt.secondary_id = NET_SENTINEL_NONE;
    pkt.param_val = param_val;
    pkt.param_flag = param_flag;
    pkt.slot_idx = slot_idx;
    pkt.primary_id = primary_id;
    pkt.secondary_id = secondary_id;
    NetSession_SendPacket(&pkt);
}
