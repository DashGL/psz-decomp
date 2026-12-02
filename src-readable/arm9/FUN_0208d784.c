// FUN_0208d784 - readable. matched: src/arm9/FUN_0208d784.c
/* Broadcast an item-use sync packet (command 8) and apply the item action locally to the member. */
#include <psz_net.h>

void NetSync_SendUseItem(void *unused_ctx, s32 slot_idx, void *item_desc, s32 item_arg)
{
    NetItemUsePkt pkt;
    NetActor *member;

    NetPacket_InitHeader(&pkt);
    NetPacket_SetMeta(&pkt, NET_PKT_GROUP_GAME, NET_CMD_USE_ITEM, sizeof(pkt));
    PlayerEquipItem_Clear(pkt.item_words);
    pkt.item_arg = 0;
    pkt.slot_idx = NET_SENTINEL_NONE;
    PlayerEquipItem_Copy(pkt.item_words, item_desc);
    pkt.item_arg = NET_TO_S16(item_arg);
    pkt.slot_idx = NET_TO_S16(slot_idx);
    NetSession_SendPacket(&pkt);
    member = PartyMgr_GetMemberActor(pkt.slot_idx);
    if (member)
        PlayerAction_UseItem(member, pkt.item_words, pkt.item_arg);
}
