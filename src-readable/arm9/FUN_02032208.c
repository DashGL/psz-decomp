// FUN_02032208 - readable. matched: src/arm9/FUN_02032208.c
/* Resolve a quest text entry using quest_id mode, section coordinates, and entry index. */
#include <psz_scene.h>

int QuestManager_GetQuestText(QuestManager *mgr, int quest_id, int col, int row, int entry_idx)
{
    int section_id = QuestManager_GetMsgBankIndex(mgr, col, row);

    if (section_id >= 0) {
        int bank_slot = Quest_SelectBankSlot(QuestId_IsMultiplayer(quest_id));
        return QuestManager_ReadMsgEntry(mgr, bank_slot, section_id, entry_idx,
                                         quest_id >= QUEST_ONLINE_ID_MIN);
    }
    return 0;
}
