// FUN_0204bf88 - readable. matched: src/arm9/FUN_0204bf88.c
/* Rebuild an aura node's 3x3 rotation matrix from its Euler XYZ angles and rotation-order flag. */
#include <psz_stage_v5.h>

void AuraFxBase_RebuildRotMtxV5(AuraFxBaseV5 *fx)
{
    MtxFx33 rot_x;
    MtxFx33 rot_y;
    MtxFx33 rot_z;
    s32 lut_idx = fx->rot_x >> CAMERA_ANGLE_SHIFT;

    MTX_RotX33_(&rot_x, g_StageSinCosLutV5[2 * lut_idx], g_StageSinCosLutV5[2 * lut_idx + 1]);
    lut_idx = fx->rot_y >> CAMERA_ANGLE_SHIFT;
    Mtx33_RotYRawV5(&rot_y, g_StageSinCosLutV5[2 * lut_idx], g_StageSinCosLutV5[2 * lut_idx + 1]);
    lut_idx = fx->rot_z >> CAMERA_ANGLE_SHIFT;
    Mtx33_RotZRawV5(&rot_z, g_StageSinCosLutV5[2 * lut_idx], g_StageSinCosLutV5[2 * lut_idx + 1]);
    Mtx33_IdentityRawV5(&fx->rot_mtx);

    if (fx->flags & FX_V5_FLAG_ALT_ROT_ORDER) {
        MTX_Concat33(&fx->rot_mtx, &rot_z, &fx->rot_mtx);
        MTX_Concat33(&fx->rot_mtx, &rot_y, &fx->rot_mtx);
        MTX_Concat33(&fx->rot_mtx, &rot_x, &fx->rot_mtx);
    } else {
        MTX_Concat33(&fx->rot_mtx, &rot_x, &fx->rot_mtx);
        MTX_Concat33(&fx->rot_mtx, &rot_z, &fx->rot_mtx);
        MTX_Concat33(&fx->rot_mtx, &rot_y, &fx->rot_mtx);
    }
}
