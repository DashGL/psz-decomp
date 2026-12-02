// FUN_02031c98 - readable. matched: src/arm9/FUN_02031c98.c
/* Return the multiplayer or solo quest table according to GameConfig. */
#include <psz_scene.h>

extern u8 g_GameConfig[];

void *QuestManager_GetActiveTable(QuestManager *mgr)
{
    int table_idx = Quest_SelectBankSlot(GameConfig_IsMultiplayer(g_GameConfig));

    return mgr->quest_tables[table_idx];
}
