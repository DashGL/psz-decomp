// FUN_02034478 - readable. matched: src/arm9/FUN_02034478.c
/* Program DS 3D hardware fog control, REG_FOG_COLOR, and density table, or disable fog. */
#include <psz_stage_col.h>

void StageFog_ApplyHardwareRegs(StageSceneCtrl *scene_ctrl, int enabled)
{
    StageFogConfig *fog = scene_ctrl->fog_valid ? &scene_ctrl->fog_cfg : 0;
    if (enabled && fog) {
        u32 fog_color;
        GX_SetFog(1, fog->mode, fog->shift, fog->depth_offset);
        fog_color = STAGE_PACK_RGB15(fog->color_r, fog->color_g, fog->color_b);
        fog_color |= fog->color_alpha << 16;
        REG_FOG_COLOR = fog_color;
        GX_SetFogTable(fog->density_table);
    } else
        GX_SetFog(0, 0, 0, 0);
}
