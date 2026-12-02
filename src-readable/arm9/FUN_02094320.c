// FUN_02094320 - readable. matched: src/arm9/FUN_02094320.c
/* Look up quest_id inside bank bank_idx (0..2) of a QuestTableSet, returning NULL if invalid. */
#include <psz_msg_ui.h>

QuestTableRow *QuestTable_FindEntry(QuestTableSet *table_set, int quest_id, int bank_idx)
{
    if (bank_idx >= 0 && bank_idx < QUEST_TABLE_GROUP_COUNT)
        return QuestTableBank_FindById(&table_set->banks[bank_idx], quest_id);
    return 0;
}
