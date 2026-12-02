// FUN_0207a5dc - readable. matched: src/arm9/FUN_0207a5dc.c
/* Advance a base technique projectile forward along its yaw heading and trigger its initial sub-effect. */
#include <psz_menu_sys.h>

int TechProj_Update(TechProj *proj)
{
    int finished = TechEffectBase_Update(proj);
    if (!finished && TechEffectBase_IsReady(proj)) {
        VecFx32 next_pos;
        s32 lut_idx;
        s32 move_speed;
        fx32 step_x, step_z;
        if (!proj->spawned_sub) {
            TechProj_SpawnInitialSubFx(proj->base.owner_id, &proj->base.pos, proj->initial_rot_y, proj->init_param_a, proj->init_param_b);
            proj->spawned_sub = 1;
        }
        lut_idx = (proj->initial_rot_y >> TECH_ANGLE_LUT_SHIFT) * 2;
        move_speed = proj->move_speed;
        step_x = (g_TechTrigLut[lut_idx] * move_speed) >> FX32_SHIFT;
        step_z = (g_TechTrigLut[lut_idx + 1] * move_speed) >> FX32_SHIFT;
        vec3_set(&next_pos, step_x + proj->base.pos.x, proj->base.pos.y, step_z + proj->base.pos.z);
        proj->base.pos = next_pos;
    }
    return finished;
}
