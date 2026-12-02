// FUN_020900e8 - readable. matched: src/arm9/FUN_020900e8.c
/* Build, validate, and transmit a network consumable packet for slot 1. */
#include <psz_ui_v4.h>

s32 NetConsumable_SendSlot1(NetPlayerActor *actor)
{
    NetConsumablePkt pkt;
    s32 net_id;

    if (actor) {
        net_id = actor->net_actor_id;
        if (NetConsumable_CanUse(net_id, NET_CONSUMABLE_SLOT_1)) {
            NetConsumable_BuildPkt(&pkt, NET_CONSUMABLE_SLOT_1, NET_CONSUMABLE_USE_COUNT);
            g_NetConsumableHead = pkt.head;
            g_NetConsumableTail = pkt.tail;
            if (NetConsumable_Validate(&g_NetConsumableHead, NET_CONSUMABLE_USE_COUNT)) {
                NetSync_SendConsumable(g_NetActionQueue, net_id, &g_NetConsumableHead, NET_CONSUMABLE_USE_COUNT);
                return 1;
            }
        }
    }
    return 0;
}
