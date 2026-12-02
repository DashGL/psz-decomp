// FUN_0208d748 - readable. matched: src/arm9/FUN_0208d748.c
/* Build and send an equipment-change sync packet (command 7) carrying a 16-byte item descriptor. */
#include <psz_net.h>

void NetSync_SendEquipItem(void *unused_ctx, u32 actor_id, void *item_desc)
{
    NetEquipItemPkt pkt;

    NetPacket_InitHeader(&pkt);
    NetPacket_SetMeta(&pkt, NET_PKT_GROUP_GAME, NET_CMD_EQUIP_ITEM, sizeof(pkt));
    PlayerEquipItem_Clear(pkt.item_words);
    pkt.actor_id = NET_SENTINEL_NONE;
    PlayerEquipItem_Copy(pkt.item_words, item_desc);
    pkt.actor_id = actor_id;
    NetSession_SendPacket(&pkt);
}
