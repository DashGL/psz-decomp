// FUN_02036148 - readable. matched: src/arm9/FUN_02036148.c
/* Apply an incoming damage or heal packet to an enemy part, updating HP, hit reaction, AI callback, status, and hit VFX. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void Enemy_ApplyHitPacket(G9DamageableEnemy *enemy, G9EnemyHitPacket *packet)
{
    G9EnemyHitContext *ctx = &packet->ctx;
    G9EnemyHitSpecTable *spec_tbl = enemy->spec_tbl;
    G9EnemyHitDamage *dmg = &packet->dmg;
    s32 part_idx = ctx->part_index;
    s32 part_count = spec_tbl->part_count;
    s32 hp_delta;
    if (part_idx < 0 || part_count <= part_idx)
        return;
    hp_delta = dmg->delta_hp;
    if (hp_delta > 0) {
        enemy->cur_hp += hp_delta;
        if (enemy->cur_hp > enemy->max_hp)
            enemy->cur_hp = enemy->max_hp;
        G9Enemy_ShowDamageNumber(enemy, hp_delta, G9_ENEMY_DMG_NUM_HEAL, ctx->part_index);
        return;
    }
    enemy->cur_hp += hp_delta;
    if (enemy->cur_hp <= 0)
        enemy->cur_hp = 1;
    {
        s32 react_pattern = -1;
        u32 impulse_extra = 0;
        s32 hit_code = dmg->hit_code;
        G9EnemyHitReactionRec *react_rec = G9_AS_HIT_REACTION_REC(
            G9Enemy_GetHitReactionRec(enemy, spec_tbl->entries[part_idx].reaction_id));
        s32 flinch_kind = dmg->flinch_kind;
        if (flinch_kind > 0 && flinch_kind < 4 && G9Enemy_CanFlinch(enemy, flinch_kind)) {
            flinch_kind = dmg->flinch_kind;
            react_pattern = react_rec->patterns[flinch_kind];
            impulse_extra = react_rec->extras[flinch_kind];
        }
        G9EnemyAi_OnPartHit(enemy->ai_obj, dmg, ctx);
        {
            G9EnemyAiHitObj *ai_obj = enemy->ai_obj;
            u32 prev_state = ai_obj->state_0c;
            ai_obj->OnHitReceived(dmg, ctx, react_pattern);
            if (prev_state != enemy->ai_obj->state_0c)
                hit_code = 0;
        }
        G9Status_ApplyHitEffects(enemy->resist_ctx, dmg);
        if (G9_IS_FALSE(enemy->enemy_kind == G9_ENEMY_KIND_NO_IMPULSE))
            G9Enemy_ApplyHitImpulse(enemy, ctx->attacker_id, impulse_extra, hit_code);
        if (G9_IS_TRUE(ctx->spawn_fx_flag == 1)) {
            s32 fx_type = dmg->fx_type;
            s32 fx_action = dmg->fx_action;
            u32 local_id = G9AreaSync_GetLocalId(g_G9AreaSyncBuf);
            G9Enemy_SpawnHitEffect(enemy, ctx->part_index, fx_type, fx_action, G9_SELECT_BOOL(ctx->attacker_id == local_id));
        }
        if (G9_IS_TRUE(dmg->flags & G9_ENEMY_DMG_FLAG_POPUP))
            G9Enemy_ShowDamageNumber(enemy, G9Math_Abs(dmg->delta_hp), G9_ENEMY_DMG_NUM_HIT, ctx->part_index);
    }
}

#ifdef __cplusplus
}
#endif
