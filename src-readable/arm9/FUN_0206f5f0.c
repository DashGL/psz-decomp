// FUN_0206f5f0 - readable. matched: src/arm9/FUN_0206f5f0.c
/* Spawn buff effect 37 one unit above an active player actor in the local area. */
#include <psz_gameplay_v5.h>

void PlayerActor_SpawnBuffEffectB(PlayerActor *actor)
{
    if (actor && PartyMgr_IsSlotInCurrentArea(actor->party_slot) == 1) {
        FieldEffectSpawn fx;
        VecFx32 base_pos;
        VecFx32 spawn_pos;

        FieldEffect_InitSpawn(&fx);
        vec3_copy(&base_pos, &actor->effect_pos);
        {
            VecFx32 up_offset;

            up_offset.x = 0;
            up_offset.y = FX32_ONE;
            up_offset.z = 0;
            Vec3_Add(&spawn_pos, &base_pos, &up_offset);
        }
        fx.pos = spawn_pos;
        fx.effect_id = PLAYER_BUFF_FX_ID_B;
        fx.owner_slot = actor->party_slot;
        fx.flags |= PLAYER_BUFF_FX_FLAG_ATTACH;
        fx.param_a = 1;
        fx.param_b = PLAYER_BUFF_FX_PARAM_B;
        fx.param_c = ~0u;
        FieldEffect_Spawn(&fx, 0, 0);
    }
}
