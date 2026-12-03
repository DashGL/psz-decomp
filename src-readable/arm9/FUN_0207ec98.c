// FUN_0207ec98 - readable. matched: src/arm9/FUN_0207ec98.c
/* Initialize a particle object from its source with randomized speed, uniform scale, and camera-aligned position jitter. */
#include "psz_game_v8.h"

void ParticleObj_InitRandomized(G8ParticleObj *particle, G8ParticleSource *src, int base_scale, int scale_spread, int pos_spread)
{
    VecFx32 jitter;
    MtxFx33 rot_mtx;
    VecFx32 scale_vec;
    G8Particle_InitFromSource(particle, src, 0);
    {
        VecFx32 lifted_pos;
        s16 cam_angles[2];
        int rand_val;
        particle->anim_speed = (G8Rng_NextRangeU32(g_G8RngState, FX32_HALF) + FX32_HALF) / 30;
        if (src->source_kind == 40) {
            u32 mult = G8Rng_NextRangeU32(g_G8RngState, 3) + 13;
            particle->duration = mult * particle->unit_time;
        }
        rand_val = base_scale + G8Rng_NextRangeU32(g_G8RngState, scale_spread);
        scale_vec.x = rand_val;
        scale_vec.y = rand_val;
        scale_vec.z = rand_val;
        particle->scale = scale_vec;
        if (pos_spread > 0) {
            int rand_y;
            rand_val = G8Rng_NextRangeU32(g_G8RngState, pos_spread * 2);
            rand_y = G8Rng_NextRangeU32(g_G8RngState, pos_spread);
            jitter.x = pos_spread - rand_val;
            jitter.y = rand_y + FX32_HALF;
            jitter.z = 0;
            cam_angles[1] = 0;
            cam_angles[0] = 0;
            G8CameraSys_GetAngles(G8CameraSys_GetInstance(), &cam_angles[1], &cam_angles[0]);
            G8Mtx33_FromAngles(&rot_mtx, cam_angles[1], cam_angles[0]);
            G8Vec3_AddRotatedOffset(&particle->pos, &particle->pos, &rot_mtx, &jitter);
        } else {
            vec3_set(&lifted_pos, particle->pos.x, particle->pos.y + FX32_HALF, particle->pos.z);
            particle->pos = lifted_pos;
        }
    }
}
