// FUN_02031ee4 - readable. matched: src/arm9/FUN_02031ee4.c
/* Free both loaded quest-table raw buffers, clear pointers, and unload message banks. */
#include <psz_scene.h>

void QuestManager_UnloadTables(QuestManager *mgr)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < QUEST_SLOT_COUNT; slot_idx++) {
        mgr->quest_tables[slot_idx] = 0;
        if (mgr->quest_table_bufs[slot_idx]) {
            psz_delete_array(mgr->quest_table_bufs[slot_idx]);
            mgr->quest_table_bufs[slot_idx] = 0;
        }
    }
    QuestManager_UnloadMsgBanks(mgr);
}
