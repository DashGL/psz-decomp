// FUN_0200cbb8 - readable. matched: src/arm9/FUN_0200cbb8.c
/* Run one main-loop frame: play timer, lid sleep check, input/audio/state updates, and 3D buffer swap. */
#define FA_SELF_0200CBB8
#include "psz_arm9_final_a.h"

int FaApp_MainTick(void)
{
    FaApp_UpdatePlayTime();
    if (FaApp_UpdateLidSleep() == 1)
        return 1;
    FaOs_GetTick();
    FaPerf_BeginFrame();
    FaInputMgr_Update();
    FaTouchMgr_Update();
    FaAudioMgr_Update();
    FaRender_BeginScene();
    FaAppReceiver_Tick(g_FaAppReceiverRaw);
    FaTaskMgr_Update();
    GameStateManager_Update(GameStateManager_GetInstance());
    FaNetMgr_Update(FaNetMgr_GetInstance());
    FaPerf_EndFrame();
    FaApp_WaitVBlanks(2);
    FaOs_GetTick();
    FaGfx_SwapAndPresent();
    FaSubSys_PostTick();
    FaRender_FlushLayerA();
    FaRender_FlushLayerB();
    FaRender_FlushLayerC();
    if (FaGameState_UsesAltSwapMode(GameStateManager_GetInstance()) == 1)
        FA_REG_GX_SWAP_BUFFERS_S32 = 1;
    else
        FA_REG_GX_SWAP_BUFFERS_S32 = 3;
    return 1;
}
