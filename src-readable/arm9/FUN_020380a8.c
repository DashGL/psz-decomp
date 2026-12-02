// FUN_020380a8 - readable. matched: src/arm9/FUN_020380a8.c
/* Store yaw on a PlayerModel3D and update its Y-axis rotation matrix from the LUT. */
#include <psz_player.h>

extern s16 g_SinCosTable[];

void PlayerModel_SetYaw(PlayerModel3D *model, u32 yaw_angle)
{
    u32 lut_idx;

    model->yaw = yaw_angle;
    lut_idx = model->yaw >> PLAYER_YAW_LUT_SHIFT;
    Model3D_SetRotYFromSinCos(&model->rot_mtx,
                              g_SinCosTable[2 * lut_idx],
                              g_SinCosTable[2 * lut_idx + 1]);
}
