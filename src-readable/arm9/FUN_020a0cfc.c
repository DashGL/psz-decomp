// FUN_020a0cfc - readable. matched: src/arm9/FUN_020a0cfc.c
/* Update play-session frame state and advance the global session frame counter. */
#include <psz_hud_sys.h>

void PlaySession_TickCounter(void)
{
    PlaySession_UpdateFrame();
    ++g_SessionFrameCount;
}
