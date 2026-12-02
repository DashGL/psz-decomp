// FUN_020ac854 - readable. matched: src/arm9/FUN_020ac854.c
/* Unequip the local actor's Mag, reset its default Mag descriptor, and sync the change over the network. */
#include <psz_ui_v3.h>

void ActorEquip_ResetMagSlot(ActorMagEquipState *actor)
{
    if (!BattlePartyActor_IsDead(actor)) {
        ActorEquip_ClearDisplaySlot(actor->actor_id, actor->mag_item, ACTOR_MAG_RESET_MODE);
        EquipBag_UnequipMag(EquipBag_GetInstance());
        BattleItemEntry_Clear(actor->mag_item);
        actor->mag_item[0] = 0;
        actor->mag_item[1] = ACTOR_MAG_SUBTYPE;
        actor->mag_item[3] = ACTOR_MAG_DEFAULT_ATTR;
        ActionActor_QueryWithMode(actor, actor->mag_item, 1);
        NetSync_SendEquipItem(actor->net_sync_ctx, actor->actor_id, actor->mag_item);
    }
}
