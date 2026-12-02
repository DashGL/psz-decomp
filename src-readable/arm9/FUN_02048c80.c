// FUN_02048c80 - readable. matched: src/arm9/FUN_02048c80.c
/* Spawn a projectile child effect using either the owner actor's yaw or fallback trajectory vectors. */
#include <psz_stage_v5.h>

void AuraFx_SpawnProjectileChildV5(AuraFxBaseV5 *fx)
{
    PlayerActorV5 *owner = BattleActor_FindByIdV5(fx->owner_id);

    if (owner) {
        u32 power_val = fx->sub_arg_b;
        u32 proj_kind = fx->sub_kind;
        if (proj_kind == 10)
            power_val = FX_V5_DOUBLE_KIND10(power_val);
        AuraFx_SpawnProjectileV5(proj_kind, &fx->pos, owner->yaw, fx->owner_id, fx->sub_arg_a, fx->sub_flags, power_val, 0);
    } else {
        void *proj = AuraFx_SpawnProjectileV5(fx->sub_kind, &fx->pos, fx->sub_yaw, fx->owner_id, fx->sub_arg_a, fx->sub_flags, fx->sub_arg_b, 0);
        if (proj)
            AuraFx_SetProjectileParamsV5(proj, fx->sub_vec_a, fx->sub_vec_b, fx->sub_vec_c);
    }
}
