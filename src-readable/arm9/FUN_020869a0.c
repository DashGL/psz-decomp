// FUN_020869a0 - readable. matched: src/arm9/FUN_020869a0.c
/* Compute the horizontal yaw angle from origin toward target relative to base_angle. */
#include <psz_gameplay_v2.h>

u16 PartyCam_CalcRelativeYaw(const VecFx32 *origin_pos, s32 base_angle, const VecFx32 *target_pos)
{
    VecFx32 delta_vec;
    u16 yaw_angle;

    Gp2_VecFx32Sub(&delta_vec, target_pos, origin_pos);
    delta_vec.y = g_ZeroFx32;
    if (GP2_ENUM_TRUE_TEST(delta_vec.x != g_ZeroVecFx32[0] ||
                           delta_vec.y != g_ZeroVecFx32[1] ||
                           delta_vec.z != g_ZeroVecFx32[2])) {
        Gp2_VecFx32Normalize(&delta_vec);
        yaw_angle = Gp2_FxAcosIdx(delta_vec.z);
        if (GP2_ENUM_TRUE_TEST(delta_vec.x < g_ZeroFx32))
            yaw_angle = PARTY_ANGLE_FULL_TURN - yaw_angle;
        return yaw_angle - base_angle;
    }
    return 0;
}
