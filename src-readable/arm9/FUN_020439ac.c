// FUN_020439ac - readable. matched: src/arm9/FUN_020439ac.c
/* Dispatch a flagged combat hit notification to a registered player or enemy actor by ID. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void CombatActor_NotifyHitV5(u32 actor_id)
{
    if (ActorId_IsPlayerV5(actor_id) || ActorId_IsEnemyV5(actor_id)) {
        CombatHitTargetCppV5 *target = CombatActor_AsHitTargetV5(StageActorRegistry_FindV5(g_StageActorRegistryV5, actor_id));
        if (target) {
            CombatHitCtxCppV5 hit_ctx;
            CombatHitDmgCppV5 hit_dmg;

            STAGE_V5_INIT_HIT_CTX(hit_ctx, actor_id);
            CombatDmg_InitStructV5(&hit_dmg);
            CombatDmg_InitStructV5(&hit_dmg);
            hit_dmg.hit_flags |= 2;
            target->OnReceiveHit(&hit_dmg, &hit_ctx);
        }
    }
}

#ifdef __cplusplus
}
#endif
