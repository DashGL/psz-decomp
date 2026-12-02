// FUN_02078a3c - readable. matched: src/arm9/FUN_02078a3c.c
/* Return 1 if the quest session feature unlock bit is set for the current play mode. */
#include <psz_quest_data.h>

int QuestSession_IsFeatureUnlocked(void)
{
    if (GameConfig_IsBlocked(g_GameConfig))
        return 0;
    if (GameConfig_IsMultiplayer(g_GameConfig)) {
        if (PartyQuestFlags_TestBit(GameConfig_GetLocalSlot(g_GameConfig), 0))
            return 1;
    } else {
        QuestSaveData *save_data = SaveMgr_GetActiveSave(SaveMgr_GetInstance());
        if (QuestSave_HasUnlockBit(save_data))
            return 1;
    }
    return 0;
}
