// FUN_0200cee8 - readable. matched: src/arm9/FUN_0200cee8.c
/* Monitor DS hinge state: enter hardware sleep if allowed, or toggle backlights and audio mute. */
#include "psz_arm9_final_a.h"

int FaApp_UpdateLidSleep(void)
{
    if (FaSession_CheckNoSleep(g_FaSleepSessionBuf) != 1) {
        if (((FA_REG_KEY_XY_EXT & FA_KEY_XY_HINGE_CLOSED) >> FA_KEY_XY_HINGE_SHIFT) == 1) {
            if (FaApp_CanEnterSleep() == 1) {
                FaPm_GoSleepMode(0xc, 0, 0);
                return 0;
            }
        }
    }
    if (((FA_REG_KEY_XY_EXT & FA_KEY_XY_HINGE_CLOSED) >> FA_KEY_XY_HINGE_SHIFT) == 1) {
        if (!g_FaAppCtx.sleep_backlight_off) {
            int top_light = 0;
            int bottom_light = 0;
            FaPm_GetBackLight(&top_light, &bottom_light);
            if (top_light == 1 || bottom_light == 1) {
                FaPm_SetBackLight(2, 0, 0, 0);
                g_FaAppCtx.sleep_backlight_off = 1;
            }
        }
        if (!g_FaAppCtx.sleep_audio_muted) {
            FaAudioMgr_MuteAll(1);
            g_FaSavedMasterVolume = FaAudioMgr_GetMasterVol();
            FaAudioMgr_SetMasterVol(0);
            FaApp_StopActiveAudio();
            g_FaAppCtx.sleep_audio_muted = 1;
        }
    } else {
        if (g_FaAppCtx.sleep_backlight_off == 1) {
            if (!FaPm_SetBackLight(2, 1, 0, 0))
                g_FaAppCtx.sleep_backlight_off = 0;
        }
        if (g_FaAppCtx.sleep_audio_muted == 1) {
            FaAudioMgr_MuteAll(0);
            FaAudioMgr_SetMasterVol(g_FaSavedMasterVolume);
            g_FaAppCtx.sleep_audio_muted = 0;
        }
    }
    return 0;
}
