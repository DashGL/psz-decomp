// FUN_0208eb54 - readable. matched: src/arm9/FUN_0208eb54.c
/* Populate a 16-byte stage switch/door sync packet with key descriptor and state fields. */
#include <psz_net.h>

void *NetSync_BuildSwitchPacket(NetSwitchSyncPkt *pkt, void *desc_key, s32 mode, s32 room_arg, u8 mask_flags, u8 linked_tag, s32 diff_id)
{
    pkt->pkt_type = NET_SWITCH_PKT_TYPE_INIT;
    pkt->reserved01 = 0;
    pkt->cmd_group = 0;
    pkt->cmd_id = 0;
    StageKey_Copy(pkt->desc_key, desc_key);
    pkt->mode = mode;
    pkt->room_arg = room_arg;
    pkt->mask_flags = mask_flags;
    pkt->linked_tag = linked_tag;
    pkt->diff_id = diff_id;
    pkt->pad0d[0] = 0;
    pkt->pad0d[1] = 0;
    pkt->pad0d[2] = 0;
    pkt->cmd_group = NET_SWITCH_CMD_GROUP;
    pkt->cmd_id = NET_SWITCH_CMD_ID;
    pkt->pkt_type = NET_SWITCH_PKT_TYPE_READY;
    return pkt;
}
