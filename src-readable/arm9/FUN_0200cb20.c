// FUN_0200cb20 - readable. matched: src/arm9/FUN_0200cb20.c
/* Shut down all game, audio, font, heap, and renderer subsystems in reverse startup order. */
#define FA_SELF_0200CB20
#include "psz_arm9_final_a.h"

#ifdef __cplusplus
extern "C" {
#endif

void FaApp_Shutdown(void)
{
    FaUiMgr_Destroy();
    FaWifiMgr_Destroy();
    FaLobbyMgr_Destroy();
    FaChatMgr_Destroy();
    FaDlpMgr_Destroy();
    FaPlayerMgr_Destroy();
    FaEnemyMgr_Destroy();
    FaQuestMgr_Destroy();
    FaNetMgr_Destroy();
    FaItemDb_Destroy();
    FaEffectMgr_Destroy();
    FaModelMgr_Destroy();
    FaFieldMgr_Destroy();
    GameStateManager_Destroy();
    FaLightMgr_Destroy();
    FaStageMgr_Destroy();
    FaCameraMgr_Destroy();
    FaTextMgr_GetInstance();
    FaTextMgr_Destroy();
    FaMsgMgr_Destroy();
    if (g_FaAppReceiverObj) {
        delete g_FaAppReceiverObj;
        g_FaAppReceiverObj = 0;
    }
    FaFontMgr_Unload(FaFontMgr_GetInstance());
    FaFontMgr_Destroy();
    FaSaveMgr_Shutdown();
    FaAudioMgr_Shutdown();
    FaTouchMgr_Shutdown();
    FaTaskMgr_Destroy();
    FaHeapMgr_Shutdown();
    FaGfx_ShutdownRenderer();
    FaOs_SleepOrExit();
}

#ifdef __cplusplus
}
#endif
