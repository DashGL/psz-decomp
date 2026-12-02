// FUN_0207a1ec - readable. matched: src/arm9/FUN_0207a1ec.c
/* Project a 3D position forward and upward by 4736 fx32 units along the given heading. */
#include <psz_menu_sys.h>

void TechPos_ProjectForward(VecFx32 *out_pos, const VecFx32 *origin_pos, s32 heading)
{
    s32 lut_idx = (heading >> TECH_ANGLE_LUT_SHIFT) << 1;
    s32 sin_val = g_TechTrigLut[lut_idx];
    s32 cos_val = g_TechTrigLut[lut_idx + 1];
    fx32 step_x = (sin_val * TECH_FORWARD_DIST_FX) >> FX32_SHIFT;
    fx32 step_z = (cos_val * TECH_FORWARD_DIST_FX) >> FX32_SHIFT;
    vec3_set(out_pos, step_x + origin_pos->x, origin_pos->y + TECH_FORWARD_DIST_FX, step_z + origin_pos->z);
}
