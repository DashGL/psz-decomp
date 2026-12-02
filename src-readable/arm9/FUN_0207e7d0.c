// FUN_0207e7d0 - readable. matched: src/arm9/FUN_0207e7d0.c
/* Update a kind-102 arcing projectile, interpolating scale and applying vertical gravity. */
#include <psz_menu_sys.h>

int TechProj102_Update(TechProjExt2 *proj)
{
    VecFx32 scale_vec;
    VecFx32 next_pos;
    int finished = TechProj_Update(&proj->proj);
    fx32 cur_scale;
    if (!finished && TechEffectBase_IsActive(proj)) {
        cur_scale = (proj->sub_limit * proj->proj.base.elapsed) / proj->proj.base.duration;
        scale_vec.x = cur_scale;
        scale_vec.y = cur_scale;
        scale_vec.z = cur_scale;
        proj->proj.base.scale = scale_vec;
        proj->proj.base.alpha = TECH_ALPHA_PROJ102;
        vec3_set(&next_pos, proj->proj.base.pos.x, proj->proj.base.pos.y - Tech_PitchToLift(proj->proj.initial_rot_x) - proj->sub_counter, proj->proj.base.pos.z);
        proj->proj.base.pos = next_pos;
        proj->sub_counter += TECH_PROJ102_GRAVITY_STEP;
    }
    return finished;
}
