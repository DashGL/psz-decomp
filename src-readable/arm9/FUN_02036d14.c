// FUN_02036d14 - readable. matched: src/arm9/FUN_02036d14.c
/* Update an enemy's ground shadow effect position (with rotated yaw offset) and optional sine-pulsing scale. */
#include "psz_game_v9.h"

void Enemy_UpdateGroundShadow(G9ShadowEnemyObj *enemy)
{
    VecFx32 shadow_pos, rot_offset, scale_vec, final_pos;
    s32 pulse_factor, pulse_prod, pulse_delta;
    G9ShadowSpecRec *spec;
    G9Enemy_UpdateShadowBase(enemy);
    spec = *enemy->spec_ref;
    shadow_pos = enemy->pos;
    shadow_pos.y = enemy->ground_y;
    if (spec->off_x || spec->off_z || spec->scale_x != spec->scale_z) {
        u16 yaw = enemy->yaw;
        s32 off_x = spec->off_x;
        s32 off_z = spec->off_z;
        G9ShadowFxNode *shadow_fx;
        rot_offset.x = off_x;
        rot_offset.y = 0;
        rot_offset.z = off_z;
        G9Vec3_RotateY(&rot_offset, yaw);
        G9Vec3_SubDelta(&final_pos, &shadow_pos, &rot_offset);
        enemy->shadow_fx->pos = final_pos;
        shadow_fx = enemy->shadow_fx;
        shadow_fx->yaw = yaw;
        G9Effect_RebuildMatrix(shadow_fx);
    } else
        enemy->shadow_fx->pos = shadow_pos;
    {
        s32 has_pulse = !!(enemy->status_mask & G9_SHADOW_FLAG_PULSE);
        if (G9_NEZ(has_pulse)) {
            s32 scale_mul;
            enemy->pulse_phase += G9_SHADOW_PULSE_ANGLE_STEP;
            pulse_factor = (G9_AS_S32(g_G9TrigTable[(G9_AS_S32(enemy->pulse_phase) >> 4) * 2]) + FX32_ONE) / 2;
            if (!(g_G9ShadowPulseFlags[1] & 1)) {
                g_G9ShadowPulseRange[1] = FX32_ONE;
                g_G9ShadowPulseFlags[1] |= 1;
            }
            if (!(g_G9ShadowPulseFlags[0] & 1)) {
                g_G9ShadowPulseRange[0] = 0x2000;
                g_G9ShadowPulseFlags[0] |= 1;
            }
            pulse_delta = g_G9ShadowPulseRange[0] - g_G9ShadowPulseRange[1];
            G9Math_MulFx32Ptr(&pulse_prod, &pulse_delta, &pulse_factor);
            scale_vec.x = spec->scale_x;
            scale_vec.y = FX32_ONE;
            scale_vec.z = spec->scale_z;
            scale_mul = pulse_prod + g_G9ShadowPulseRange[1];
            scale_vec.x = G9_FX_MUL_ROUND(scale_vec.x, scale_mul);
            scale_vec.y = G9_FX_MUL_ROUND(scale_vec.y, scale_mul);
            scale_vec.z = G9_FX_MUL_ROUND(scale_vec.z, scale_mul);
            enemy->shadow_fx->scale = scale_vec;
        }
    }
}
