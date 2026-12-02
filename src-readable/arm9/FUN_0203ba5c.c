// FUN_0203ba5c - readable. matched: src/arm9/FUN_0203ba5c.c
/* Flag a player actor action state and optionally emit a local combat wave event at its position. */
#include <psz_stage_v5.h>

s32 PlayerActor_TriggerActionWaveV5(PlayerActorV5 *actor, s32 action_idx, s32 emit_wave, s32 alt_mode)
{
    PlayerAtkEventV5 atk_ev;
    VecFx32 actor_pos;
    s32 triggered = 0;

    if (action_idx >= 0) {
        if (alt_mode == 1)
            actor->flags |= PLAYER_V5_FLAG_ALT_ACTION;
        else
            actor->flags |= PLAYER_V5_FLAG_BIT2;
        if (emit_wave && PartyMgr_IsLocalSlotV5(actor->net_actor_id)) {
            AtkEvent_InitV5(&atk_ev);
            vec3_copy(&actor_pos, &actor->pos);
            atk_ev.pos = actor_pos;
            atk_ev.yaw = actor->yaw;
            atk_ev.owner_id = actor->net_actor_id;
            atk_ev.atk_type = PLAYER_V5_ATK_TYPE_WAVE;
            AtkEvent_SpawnV5(&atk_ev, 0, 4);
        }
        triggered = 1;
    }
    return triggered;
}
