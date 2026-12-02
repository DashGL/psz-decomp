// FUN_020b0990 - readable. matched: src/arm9/FUN_020b0990.c
/* Allocate and configure a 284-byte stage projectile effect, positioning it and setting mode-dependent yaw. */
#include <psz_ui_v6.h>

StageProjFxObj *StageProjFx_SpawnConfigured(void *parent, s32 slot_idx, s32 proj_mode, s32 param_val, VecFx32 *spawn_pos, u16 base_yaw)
{
    if (slot_idx >= 0 && slot_idx < STAGE_PROJ_SLOT_LIMIT) {
        StageProjFxObj *proj = UiV6_ProjAllocObj(STAGE_PROJ_ALLOC_BYTES);
        if (proj)
            proj = UiV6_ProjCtor(proj, parent, slot_idx, proj_mode, param_val);
        if (proj) {
            UiV6_ProjSetPos(proj, spawn_pos->x, spawn_pos->y, spawn_pos->z);
            switch (proj_mode) {
            case 2:
                UiV6_ProjSetYaw(proj, UIV6_TO_U16(UiV6_ProjCalcDefaultYaw(proj) - STAGE_PROJ_QUARTER_TURN));
                break;
            case 3:
                proj->step_speed = STAGE_PROJ_MODE3_SPEED;
                proj->mode3_param = STAGE_PROJ_MODE3_PARAM;
                UiV6_ProjSetYaw(proj, UiV6_ProjCalcDefaultYaw(proj));
                break;
            case 4:
                UiV6_ProjSetYaw(proj, UIV6_TO_U16(base_yaw - STAGE_PROJ_HALF_TURN));
                break;
            default:
                UiV6_ProjSetYaw(proj, base_yaw);
                break;
            }
            return proj;
        }
    }
    return 0;
}
