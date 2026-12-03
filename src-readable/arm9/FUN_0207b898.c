// FUN_0207b898 - readable. matched: src/arm9/FUN_0207b898.c
//
// Ticks a Zonde lightning strike effect: attaches its bolt renderer on first
// active frame, spawns alternating vertical beam segments, and triggers the
// ground impact burst and shock hitbox once the bolt reaches the floor.

#include "psz_arm9_final_c.h"

int ZondeEffect_Update(FcZondeEffect *fx)
{
    int finished = FC_EffectBaseTick(fx);
    void *child;
    FcTechEffectDesc beam, burst;
    FcTechKey4 key_alt, key_std;
    VecFx32 target, impact_pt;
    int hit_desc[13];
    VecFx32 adjusted, top, bottom, ground, scale, fallback;

    if (!finished && FC_EffectIsActive(fx)) {
        if (fx->started == 0 && (child = fx->child)) {
            if (child) {
                FC_ChildSetRenderCb(child, FC_ZondeRenderCb);
                FC_ChildSetOwner(child, fx);
                fx->started = 1;
            }
            if (fx->alt_mode) {
                key_alt = FC_ZondeKeyMode1;
                FC_EffectLoadTex(&fx->tex_slot_a, &fx->tex_slot_b, 140, &key_alt, 0);
            } else {
                key_std = FC_ZondeKeyMode0;
                FC_EffectLoadTex(&fx->tex_slot_a, &fx->tex_slot_b, 20, &key_std, 0);
            }
            if (fx->target_handle != -1 && FC_TargetGetWorldPos(&target, fx->target_handle, fx->target_sub)) {
                adjusted.x = target.x;
                adjusted.y = fx->seg_height * fx->seg_count;
                adjusted.z = target.z;
                fx->pos = adjusted;
            }
            FC_SfxPlayAtPos(3, 7, &fx->pos, -1);
        }
        if ((fx->elapsed_ticks / fx->tick_scale) & 1) {
            FC_EffectDescInit(&beam);
            beam.f.pos = fx->pos;
            if (fx->alt_mode)
                beam.f.effect_id = 142;
            else
                beam.f.effect_id = 34;
            beam.f.caster_id = fx->caster_id;
            FC_EffectDescLoadRes(&beam, beam.f.effect_id);
            FC_EffectDescSetKind(&beam, beam.f.effect_id);
            {
                int pos_z = fx->pos.z;
                int pos_x = fx->pos.x;
                bottom.x = pos_x;
                bottom.y = 0;
                bottom.z = pos_z;
            }
            vec3_set(&top, fx->pos.x, fx->bolt_radius, fx->pos.z);
            FC_ZondeSpawnBeam(&beam, fx->tier_index, &top, &bottom);
        }
        if (fx->burst_spawned == 0 && fx->lane_steps[0] > fx->seg_count) {
            FC_EffectDescInit(&burst);
            ground.x = fx->pos.x;
            ground.y = 0;
            ground.z = fx->pos.z;
            burst.f.pos = ground;
            vec3_set(&scale, fx->burst_scale, fx->burst_scale, fx->burst_scale);
            burst.f.scale = scale;
            if (fx->alt_mode)
                burst.f.effect_id = 141;
            else
                burst.f.effect_id = 101;
            burst.f.caster_id = fx->caster_id;
            FC_EffectSpawnDesc(&burst, 0, 0);
            fx->burst_spawned = 1;
            if ((FC_ActorIdIsLocalPlayer(fx->caster_id) || FC_ActorIdIsNpcAlly(fx->caster_id)) && !fx->alt_mode) {
                {
                    int pos_z = fx->pos.z;
                    int pos_x = fx->pos.x;
                    impact_pt.x = pos_x;
                    impact_pt.y = 0;
                    impact_pt.z = pos_z;
                }
                if (fx->target_handle != -1 && !FC_TargetGetWorldPos(&impact_pt, fx->target_handle, fx->target_sub)) {
                    fallback.x = fx->pos.x;
                    fallback.y = 0;
                    fallback.z = fx->pos.z;
                    impact_pt = fallback;
                }
                FC_HitDescInit(hit_desc);
                hit_desc[0] = fx->caster_id;
                hit_desc[3] = 23;
                hit_desc[5] = 3;
                hit_desc[6] = 9;
                hit_desc[7] = 1;
                FC_GroundMarkerSpawn(0, hit_desc, &impact_pt, 4096);
            }
        }
    }
    return finished;
}
