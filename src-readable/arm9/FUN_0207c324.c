// FUN_0207c324 - readable. matched: src/arm9/FUN_0207c324.c
/* Update a lightning/beam technique effect: bind render callback and VRAM texture, spawn odd-tick bursts, and trigger AoE impact. */
#define G9_IMPORT_W1_W4_CALLS
#include "psz_game_v9.h"

static inline void g9_set_vec3(VecFx32 *dst, s32 x, s32 y, s32 z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

s32 BeamTechFx_Step(G9BeamTechFx *beam)
{
    s32 base_result = G9Effect_UpdateBase(beam);
    if (!base_result && G9Effect_IsActive(beam)) {
        if (!beam->cb_bound) {
            void *render_node = beam->render_node;
            if (render_node) {
                G9TexName16 tex_name;
                if (render_node) {
                    G9RenderNode_SetPostCb(render_node, G9BeamFx_PostRenderCb);
                    G9RenderNode_SetPostCtx(render_node, beam);
                    beam->cb_bound = 1;
                }
                tex_name = g_G9LightningTexName;
                TexDict_ResolveVramOffsets(&beam->tex_vram, &beam->pal_vram, G9_BEAM_TEX_RES_IDX, &tex_name, 0);
                if (!beam->skip_spark)
                    G9BeamFx_SpawnSpark(beam->owner_id, &beam->pos, beam->yaw, 2, 8);
            }
        }
        if ((beam->elapsed_frames / beam->frame_rate) & 1) {
            G9EffectSpawnDesc trail_desc;
            void *spawned;
            G9EffectParam_Init(&trail_desc);
            trail_desc.pos = beam->pos;
            trail_desc.effect_kind = G9_BEAM_TRAIL_FX_KIND;
            trail_desc.owner_id = G9_AS_U32(beam->owner_id);
            G9EffectDesc_LoadPreset(&trail_desc, G9_BEAM_TRAIL_FX_KIND);
            G9ResDesc_LoadByIndex(G9_AS_U16_PTR(&trail_desc), G9_AS_S32(trail_desc.effect_kind));
            spawned = G9BurstFx_SpawnSpan(&trail_desc, beam->tech_tier, &beam->start_pos, &beam->pos);
            if (spawned)
                G9BurstFx_SetFadeMode(spawned, 1, 2);
        }
        if (beam->impact_frame > beam->elapsed_frames) {
            G9BeamFx_OnImpactStart(beam);
            if (G9Actor_IsLocalPlayer(G9_AS_U32(beam->owner_id)) || G9Actor_IsAllyNpc(G9_AS_U32(beam->owner_id))) {
                VecFx32 hit_pos;
                G9ImpactQuery13 impact;
                g9_set_vec3(&hit_pos, beam->pos.x, 0, beam->pos.z);
                if (beam->target_actor != -1 && !G9BeamFx_SnapTargetPos(&hit_pos, beam->target_actor, beam->target_part)) {
                    VecFx32 fallback_pos;
                    g9_set_vec3(&fallback_pos, beam->pos.x, 0, beam->pos.z);
                    hit_pos = fallback_pos;
                }
                G9HitQuery_Init(&impact);
                impact.words[0] = beam->owner_id;
                impact.words[3] = G9_BEAM_IMPACT_POWER;
                impact.words[5] = 3;
                impact.words[6] = 9;
                impact.words[7] = 1;
                G9Impact_SpawnAoE(0, &impact, &hit_pos, FX32_ONE);
            }
        }
    }
    return base_result;
}
