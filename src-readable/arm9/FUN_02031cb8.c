// FUN_02031cb8 - readable. matched: src/arm9/FUN_02031cb8.c
/* Look up a quest entry by quest_id in the appropriate multi/solo quest table. */
#include <psz_scene.h>

int QuestManager_FindQuestEntry(QuestManager *mgr, u32 quest_id, void *out_entry)
{
    int table_idx = Quest_SelectBankSlot(QuestId_IsMultiplayer(quest_id));
    void *table = mgr->quest_tables[table_idx];

    if (table)
        return QuestTable_FindEntry(table, quest_id, out_entry);
    return 0;
}
