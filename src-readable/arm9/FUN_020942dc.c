// FUN_020942dc - readable. matched: src/arm9/FUN_020942dc.c
/* Return group slot group_idx (0..2) from group_list, or the global fallback slot when out of range. */
#include <psz_msg_ui.h>

QuestTableGroupSlot *QuestTable_GetGroupSlot(QuestTableGroupList *group_list, int group_idx)
{
    if (group_idx >= 0 && group_idx < QUEST_TABLE_GROUP_COUNT)
        return &group_list->groups[group_idx];
    return g_QuestTableFallbackSlot;
}
