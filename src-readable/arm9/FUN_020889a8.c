// FUN_020889a8 - readable. matched: src/arm9/FUN_020889a8.c
/* Play, pause, or stop the ambient sound handle owned by a stage ambient prop. */
#include <psz_ui_v4.h>

void StageAmbientProp_SetSoundMode(StageAmbientProp *prop, s32 sound_mode)
{
    void *sound_mgr;

    if (sound_mode == STAGE_PROP_MODE_PLAY) {
        sound_mgr = StageSoundMgr_Get();
        if (sound_mgr)
            StageSoundMgr_Play(sound_mgr, prop->sound_handle);
    } else if (sound_mode == STAGE_PROP_MODE_PAUSE) {
        sound_mgr = StageSoundMgr_Get();
        if (sound_mgr)
            StageSoundMgr_Pause(sound_mgr, prop->sound_handle);
    } else if (sound_mode == STAGE_PROP_MODE_STOP) {
        sound_mgr = StageSoundMgr_Get();
        if (sound_mgr) {
            StageSoundMgr_Stop(sound_mgr, prop->sound_handle);
            prop->sound_handle = STAGE_PROP_SOUND_NONE;
        }
    }
}
