// FUN_020a36e8 - readable. matched: src/arm9/FUN_020a36e8.c
/* Reset a stage switch's animation state and spawn its open/close 3D sound effect when audio is enabled. */
#include <psz_ui_v6.h>

void StageSwitchObj_ApplyStateFx(StageSwitchObj *sw, s32 new_state)
{
    if (new_state == 4) {
        sw->state_timer = 0;
        UiV6_StageSwitchResetAnim(sw->anim_ctrl);
    } else if (new_state == 5)
        sw->state_timer = 0;
    else if (new_state == 0) {
        sw->state_timer = 0;
        UiV6_StageSwitchResetAnim(sw->anim_ctrl);
        if (!UiV6_IsFieldAudioMuted()) {
            VecFx32 fx_pos = sw->pos;
            UiV6_SpawnStageFxAt(STAGE_SWITCH_SFX_GROUP, STAGE_SWITCH_SFX_OPEN, &fx_pos);
        }
    } else if (new_state == 1) {
        if (!UiV6_IsFieldAudioMuted()) {
            VecFx32 fx_pos = sw->pos;
            UiV6_SpawnStageFxAt(STAGE_SWITCH_SFX_GROUP, STAGE_SWITCH_SFX_CLOSE, &fx_pos);
        }
    } else if (new_state == 2) {
        if (!UiV6_IsFieldAudioMuted()) {
            VecFx32 fx_pos = sw->pos;
            UiV6_SpawnStageFxAt(STAGE_SWITCH_SFX_GROUP, STAGE_SWITCH_SFX_CLOSE, &fx_pos);
        }
    } else if (new_state == 3) {
        sw->state_timer = 0;
        UiV6_StageSwitchResetAnim(sw->anim_ctrl);
        if (!UiV6_IsFieldAudioMuted()) {
            VecFx32 fx_pos = sw->pos;
            UiV6_SpawnStageFxAt(STAGE_SWITCH_SFX_GROUP, STAGE_SWITCH_SFX_OPEN, &fx_pos);
        }
    }
}
