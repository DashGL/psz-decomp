// FUN_020b13e8 - readable. matched: src/arm9/FUN_020b13e8.c
/* Emit state-timed 3D positional sound effects on key animation frames and advance the sound frame counter. */
#include <psz_ui_v6.h>

void StageProjFx_TickTimedSfx(StageProjFxObj *proj)
{
    switch (proj->active_state) {
    case 0:
        break;
    case 1:
        if (proj->sfx_frame == STAGE_PROJ_SFX_FRAME_1A) {
            VecFx32 pos_a;
            s16 vol_pan_a[2];
            vec3_copy(&pos_a, &proj->origin);
            UiV6_Audio3DCalcVolPan(vol_pan_a, UiV6_Audio3DMgrGet(), &pos_a, 0);
            UiV6_PlayUiSfx(STAGE_PROJ_SFX_BANK_A, 1, vol_pan_a[0], vol_pan_a[1], proj->owner_id);
        } else if (proj->sfx_frame == STAGE_PROJ_SFX_FRAME_1B) {
            VecFx32 pos_b;
            s16 vol_pan_b[2];
            vec3_copy(&pos_b, &proj->origin);
            UiV6_Audio3DCalcVolPan(vol_pan_b, UiV6_Audio3DMgrGet(), &pos_b, 0);
            UiV6_PlayUiSfx(STAGE_PROJ_SFX_BANK_A, 0, vol_pan_b[0], vol_pan_b[1], proj->owner_id);
        }
        break;
    case 2:
        if (proj->sfx_frame == STAGE_PROJ_SFX_FRAME_2) {
            VecFx32 pos_c;
            s16 vol_pan_c[2];
            vec3_copy(&pos_c, &proj->origin);
            UiV6_Audio3DCalcVolPan(vol_pan_c, UiV6_Audio3DMgrGet(), &pos_c, 0);
            UiV6_PlayUiSfx(STAGE_PROJ_SFX_BANK_B, 0, vol_pan_c[0], vol_pan_c[1], proj->owner_id);
        }
        break;
    case 3:
        if (proj->sfx_frame == STAGE_PROJ_SFX_FRAME_3) {
            VecFx32 pos_d;
            s16 vol_pan_d[2];
            vec3_copy(&pos_d, &proj->origin);
            UiV6_Audio3DCalcVolPan(vol_pan_d, UiV6_Audio3DMgrGet(), &pos_d, 0);
            UiV6_PlayUiSfx(STAGE_PROJ_SFX_BANK_C, 0, vol_pan_d[0], vol_pan_d[1], proj->owner_id);
        }
        break;
    case 4:
        break;
    }
    ++proj->sfx_frame;
}
