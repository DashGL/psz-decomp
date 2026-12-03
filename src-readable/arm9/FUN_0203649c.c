// FUN_0203649c - readable. matched: src/arm9/FUN_0203649c.c
/* Tick enemy status ailment timers, transition ailment visuals and spawn/destroy ailment VFX, and sync anchor position. */
#define G9_IMPORT_W1_W4_CALLS
#include "psz_game_v9.h"

void Enemy_UpdateAilmentVisual(G9EnemyAilmentActor *enemy)
{
    s32 ailment_state, has_anchor;
    G9FlashEffectDesc freeze_desc, ailment_desc;
    u32 fx_scale;
    VecFx32 anchor_pos, scale_a, scale_b;
    G9Status_TickTimers(enemy->resist_ctx);
    ailment_state = G9EnemyResist_GetBase(enemy->resist_ctx);
    if (ailment_state != G9_AS_S32(enemy->cur_ailment)) {
        if (enemy->cur_ailment != ~0u) {
            if (enemy->ailment_fx) {
                G9Effect_SetDoneCallback(enemy->ailment_fx, 0, 0, 0);
                G9Effect_DestroyDirect(enemy->ailment_fx);
                enemy->ailment_fx = 0;
            }
            switch (enemy->cur_ailment) {
            case 0:
            case 3:
            case 4:
                break;
            case 1:
                G9Enemy_ClearAilmentVisual(enemy, 1);
                break;
            case 2:
                G9Enemy_ClearAilmentVisual(enemy, 1);
                break;
            case 5:
                AnimTrackSys_UpdateSpeeds(enemy);
                break;
            }
        }
        if (ailment_state != -1) {
            G9EffectParam_Init(&freeze_desc);
            switch (ailment_state) {
            case 0:
            case 3:
            case 4:
                break;
            case 1:
                fx_scale = (*enemy->spec_words)[11];
                freeze_desc.fx_kind = G9_AILMENT_FX_FREEZE_KIND;
                scale_a.x = G9_AS_S32(fx_scale);
                scale_a.y = G9_AS_S32(fx_scale);
                scale_a.z = G9_AS_S32(fx_scale);
                freeze_desc.scale = scale_a;
                enemy->ailment_fx = G9_AS_AILMENT_FX_INST(G9Effect_Spawn(&freeze_desc, 0, 0));
                if (enemy->ailment_fx) {
                    enemy->ailment_fx->end_frame = G9_AILMENT_FX_FREEZE_DUR;
                    G9Effect_SetDoneCallback(enemy->ailment_fx, G9Enemy_OnAilmentFxDone, enemy, 0);
                }
                G9Enemy_StartAilmentVisual(enemy, 1);
                break;
            case 2:
                G9Enemy_StartAilmentVisual(enemy, 1);
                break;
            case 5:
                AnimTrackSys_UpdateSpeeds(enemy);
                break;
            }
        }
    }
    has_anchor = 0;
    if (ailment_state != -1)
        has_anchor = Entity_ResolveAnchorWorldPos(enemy, &anchor_pos);
    if (ailment_state != -1 && ailment_state != 1 && !enemy->ailment_fx && has_anchor
        && G9Lighting_IsActorLit(g_G9LightingMgr, enemy->actor_id)) {
        G9EffectParam_Init(&ailment_desc);
        ailment_desc.fx_kind = G9_AS_S32(g_G9AilmentFxKindTbl[ailment_state]);
        fx_scale = (*enemy->spec_words)[11];
        scale_b.x = G9_AS_S32(fx_scale);
        scale_b.y = G9_AS_S32(fx_scale);
        scale_b.z = G9_AS_S32(fx_scale);
        ailment_desc.scale = scale_b;
        enemy->ailment_fx = G9_AS_AILMENT_FX_INST(G9Effect_Spawn(&ailment_desc, 0, 0));
        if (enemy->ailment_fx)
            G9Effect_SetDoneCallback(enemy->ailment_fx, G9Enemy_OnAilmentFxDone, enemy, 0);
    }
    if (enemy->ailment_fx && has_anchor)
        enemy->ailment_fx->pos = anchor_pos;
    enemy->cur_ailment = G9_AS_U32(ailment_state);
}
