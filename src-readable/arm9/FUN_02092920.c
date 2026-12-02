// FUN_02092920 - readable. matched: src/arm9/FUN_02092920.c
/* Reset a stage projectile's flags and effect on mode 0, or snap it to its spawn position on mode 1. */
#include <psz_ui_v4.h>

void StageProjectile_SetMode(StageProjectile *proj, s32 proj_mode)
{
    if (proj_mode == 0) {
        proj->proj_flags &= ~STAGE_PROJ_FLAG_EXPIRED;
        proj->proj_flags &= ~STAGE_PROJ_FLAG_HIT;
        proj->life_ticks = 0;
        StageEffect_Reset(proj->effect_ctrl);
    } else if (proj_mode == 1) {
        StageObj_SetPos(proj, &proj->spawn_pos);
        StageObj_SetTransform(proj, &proj->spawn_pos, proj->yaw);
        StageEffect_SetTransform(proj->effect_ctrl, &proj->spawn_pos, proj->yaw);
    }
}
