// FUN_020ac6fc - readable. matched: src/arm9/FUN_020ac6fc.c
/* Unequip a live player actor's weapon slot, reset its descriptor, refresh profile stats, and broadcast sync. */
#include <psz_ui_v5.h>

void PlayerActor_UnequipWeaponAndSync(PlayerEquipActor *actor)
{
    if (!FieldActor_IsDownOrLocked(actor)) {
        NetItem_DropOrUnequip(actor->actor_id, actor->weapon_slot, 0);
        ItemDesc_Reset(actor->weapon_slot);
        actor->weapon_slot[0] = 0;
        actor->weapon_slot[1] = 0;
        PlayerActor_ApplyWeaponSlot(actor, actor->weapon_slot);
        if (!PlayerActor_HasQueuedMotion(actor))
            actor->idle_anim_id = PLAYER_UNEQUIP_IDLE_ANIM;
        PlayerProfile_RefreshEquip(PlayerProfile_GetInstance());
        NetSync_SendWeaponSlot(actor->net_sync_sub, actor->actor_id, actor->weapon_slot);
    }
}
