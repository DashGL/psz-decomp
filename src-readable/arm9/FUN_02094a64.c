// FUN_02094a64 - readable. matched: src/arm9/FUN_02094a64.c
/* Reset the player actor's sound voice state and stop any active sound handle. */
#include <psz_ui_v4.h>

void NetPlayerSound_Release(NetPlayerSoundCtrl *sound_ctrl)
{
    u32 active_handle;

    SoundVoice_Reset(sound_ctrl->voice_state);
    active_handle = sound_ctrl->sound_handle;
    if (active_handle != NET_PLAYER_SOUND_NONE) {
        SoundSys_StopHandle(SoundSys_GetInstance(), active_handle);
        sound_ctrl->sound_handle = NET_PLAYER_SOUND_NONE;
    }
}
