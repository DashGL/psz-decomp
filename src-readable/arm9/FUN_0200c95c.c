// FUN_0200c95c - readable. matched: src/arm9/FUN_0200c95c.c
/* Initialize DS hardware, audio, font, game managers, and request the initial game state transition. */
#define FA_SELF_0200C95C
#include "psz_arm9_final_a.h"

int FaApp_StartupInit(void)
{
    unsigned long long rng_seed;
    void *receiver_obj;
    int next_state;

    FaOs_Init();
    FaOs_InitTick();
    FaOs_InitAlarm();
    FaFs_Init();
    FaTp_Init();
    FaRtc_Init();
    FaCard_SetCacheFlushThreshold(16);
    FaGx_Init();
    FA_REG_DISPCNT_SUB &= FA_DISPCNT_DISPLAY_OFF_MASK;
    FaDisplay_InitHardware();
    FaGfx_InitRenderer();
    FaGx_DispOn();
    FA_REG_DISPCNT_SUB |= FA_DISPCNT_DISPLAY_ON;

    rng_seed = PSZ_GenerateRandomSeed64();
    FaRng_Seed(FA_UINT(rng_seed), FA_UINT(rng_seed >> 32));
    FaHeapMgr_Init();
    FaTaskMgr_Create();
    FaSubSys_SetDmaMask(~0u);
    FaInputMgr_Init();
    FaTouchMgr_Init();

    FaAudioMgr_Init(0x2a000);
    FaAudioMgr_SetConfig(0x6d, 0);
    FaAudioMgr_SetupGroups(6, g_FaSoundGroupSizes);
    FaAudioMgr_OpenArchive(g_FaSoundArchivePath);
    FaAudioMgr_LoadBank(g_FaSoundBank0Path, 0);
    FaAudioMgr_LoadBank(g_FaSoundBank1Path, 1);
    FaAudioMgr_LoadBank(g_FaSoundBank2Path, 2);
    FaAudioMgr_LoadBank(g_FaSoundBank3Path, 3);
    FaAudioMgr_LoadBank(g_FaSoundBank4Path, 4);
    FaAudioMgr_LoadBank(g_FaSoundBank5Path, 5);
    FaAudioMgr_SetChannel(0, -1);
    FaAudioMgr_FinalizeInit();

    FaFontMgr_Create();
    FaFontMgr_Load(FaFontMgr_GetInstance(), g_FaFontResourcePath);
    FaSaveMgr_Init();

    receiver_obj = FaAlloc_NewBlock(32);
    if (receiver_obj)
        receiver_obj = FaAppReceiver_Ctor(receiver_obj, 0);
    g_FaAppReceiverPtr = receiver_obj;

    FaMapMgr_Create();
    FaCameraMgr_Create();
    FaStageMgr_Create();
    FaLightMgr_Create();
    GameStateManager_Create();
    FaFieldMgr_Create();
    FaMsgMgr_Create();
    FaTextMgr_GetInstance();
    FaTextMgr_Init();
    FaItemDb_Create();
    FaNetMgr_Create();
    FaModelMgr_Create();
    FaEffectMgr_Create();
    FaQuestMgr_Create();
    FaEnemyMgr_Create();
    FaPlayerMgr_Create();
    FaChatMgr_Create();
    FaLobbyMgr_Create();
    FaWifiMgr_Create();
    FaUiMgr_Create();
    FaDlpMgr_Create();

    if ((FaInputMgr_ReadHeld() & FA_PAD_TEST_MODE_COMBO) == FA_PAD_TEST_MODE_COMBO)
        GameStateManager_RequestTransition(GameStateManager_GetInstance(), 16, 0);
    else {
        int curr_state;
        next_state = GameStateManager_GetInstance()->next_state;
        curr_state = GameStateManager_GetInstance()->curr_state;
        if (curr_state == next_state) {
            if (!FaNet_HasPendingSession()) {
                FaBoot_SetInitialMode();
                GameStateManager_RequestTransition(GameStateManager_GetInstance(), 14, 0);
            } else
                GameStateManager_RequestTransition(GameStateManager_GetInstance(), 14, 0);
        }
    }
    return 1;
}
