// FUN_0200d024 - readable. matched: src/arm9/FUN_0200d024.c
/* Wait until the VBlank counter reaches the requested frame count unless the current state skips frame pacing. */
#include "psz_arm9_final_a.h"

void FaApp_WaitVBlanks(int target_frames)
{
    if (!FaGameState_SkipsFrameWait(GameStateManager_GetInstance())) {
        do { FaOs_WaitVBlankIntr(); } while (target_frames > g_FaAppCtxWords[1]);
        g_FaAppCtxWords[1] = 0;
    }
}
