// FUN_0209f8d8 - readable. matched: src/arm9/FUN_0209f8d8.c
/* Start the stage warp cooldown and emit its activation sound effect once at the warp position. */
#include <psz_ui_v3.h>

void StageWarpObj_PlayActivateSfx(StageWarpObj *warp)
{
    if (!warp->sfx_played) {
        UiV3_Vec3U32 sfx_pos;

        warp->cooldown_frames = STAGE_WARP_SFX_COOLDOWN;
        sfx_pos = warp->position;
        StageSfx_PlayAtPos(STAGE_WARP_SFX_GROUP, STAGE_WARP_SFX_ID, &sfx_pos);
        warp->sfx_played = 1;
    }
}
