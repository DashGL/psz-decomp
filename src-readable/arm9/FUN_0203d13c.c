// FUN_0203d13c - readable. matched: src/arm9/FUN_0203d13c.c
/* Search the player's inventory for a Scape Doll, consume it if available, and spawn a revive event. */
#include <psz_stage_v5.h>

s32 PlayerActor_TryUseScapeDollV5(PlayerActorV5 *actor)
{
    s32 slot_idx;
    PlayerResMgrV5 *res_mgr = ResMgr_GetInstanceV5();
    PlayerInvBagV5 *bag = &res_mgr->bag;
    PlayerItemRec16V5 *items = bag->items;
    s32 item_count = bag->count;

    if (items) {
        for (slot_idx = 0; slot_idx < item_count; slot_idx++) {
            u8 *item_bytes = items[slot_idx].bytes;
            if (item_bytes[0] == 3
                && item_bytes[1] == 0
                && item_bytes[2] == 10
                && InvBag_CanConsumeV5(bag, slot_idx, 0, 1) == 1) {
                PlayerAtkEventV5 atk_ev;
                VecFx32 spawn_pos;
                VecFx32 *actor_pos;

                InvBag_ConsumeItemV5(bag, slot_idx, 1);
                AtkEvent_InitV5(&atk_ev);
                atk_ev.atk_type = PLAYER_V5_ATK_TYPE_SCAPE;
                atk_ev.owner_id = actor->net_actor_id;
                actor_pos = &actor->pos;
                vec3_set(&spawn_pos, actor_pos->x, actor_pos->y, actor_pos->z);
                atk_ev.pos = spawn_pos;
                atk_ev.hit_count = 1;
                atk_ev.radius = 20;
                atk_ev.target_id = STAGE_V5_HANDLE_NONE;
                atk_ev.flags_b |= PLAYER_V5_SCAPE_FLAG;
                atk_ev.flags_a = 0;
                AtkEvent_SpawnV5(&atk_ev, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
