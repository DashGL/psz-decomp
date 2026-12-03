// FUN_0200d064 - readable. matched: src/arm9/FUN_0200d064.c
/* Advance the millisecond play timer from elapsed hardware ticks while active and below the cap. */
#define FA_SELF_0200D064
#include "psz_arm9_final_a.h"

void FaApp_UpdatePlayTime(void)
{
    unsigned long long now_tick = FaOs_GetTick();
    if (g_FaAppCtx.play_time_ms / FA_MS_PER_SECOND <= FA_PLAYTIME_MAX_SECONDS) {
        if (FaSession_IsPlayTimerActive(&g_FaSleepSessionFlag) || !g_FaAppCtx.sleep_backlight_off)
            g_FaAppCtx.play_time_ms += FA_UINT(((now_tick - g_FaAppCtx.last_tick) << 6) / FA_TICK_DIVISOR_MS);
    }
    g_FaAppCtx.last_tick = now_tick;
}
