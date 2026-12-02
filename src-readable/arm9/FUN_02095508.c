// FUN_02095508 - readable. matched: src/arm9/FUN_02095508.c
/* Compute revive/recovery HP based on event type for an incapacitated player and send the sync event. */
#include <psz_ui_v4.h>

void NetPlayerActor_SyncHitDamage(NetPlayerActor *actor, s32 dmg_type)
{
    if (PlayerActor_IsIncapacitated(actor)) {
        s32 net_id = actor->net_actor_id;
        s32 amount = actor->max_hp;

        if (dmg_type == NET_PLAYER_DMG_TYPE_HALF)
            amount /= 2;
        else if (dmg_type == NET_PLAYER_DMG_TYPE_ONE)
            amount = 1;
        NetPlayer_DispatchDamageSync(&actor->vtable_sound, net_id, amount, 0, NET_PLAYER_DMG_SYNC_KIND);
    }
}
